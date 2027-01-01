// Functions of shared/distantterrain/BGSTerrainChunk in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <Windows.h>
#include <emmintrin.h>
#include <limits.h>
#include "shared/Bucket.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/EntryManager.h"
#include "shared/EntryNode.h"
#include "shared/Extra.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/Member18_Object.h"
#include "shared/Member20_Object.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerBlockPool.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/Ring.h"
#include "shared/SlotBlock.h"
#include "shared/StreamRequest.h"
#include "shared/StreamRequestKey.h"
#include "shared/TreeNode.h"
#include "shared/VolInt.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "shared/Sink.h"
#include "types/BGSTerrainNode.h"
#include "types/BGSTerrainChunk.h"
#include "types/BGSTerrainManager.h"
#include "types/BSGeometry.h"
#include "types/BSMultiBoundNode.h"
#include "shared/EntryBase.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"
#include "enums/BSResource_EntryDBBaseUtil_TryFailAction.h"
#include "layout/BSResource_RHandleType_Entry_BGSTerrainChunk.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "NiPoint3.h"

namespace BSResource { struct ID; }

// @f4 0x1407b86b0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSTerrainChunk_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1407b86d0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSTerrainChunk_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::BGSTerrainChunk_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x1407b8710  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSTerrainChunk_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1407b8720  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainChunk_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainChunk_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSTerrainChunk_lambda_3917b636_operator_call

// @f4 0x1407b8770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainChunk_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerrainChunk_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTerrainChunk_lambda_4b841932_operator_call

// @f4 0x1407b87e0  shared/distantterrain/BGSTerrainChunk.cpp:579
namespace ns_BGSBtrDB_DBTraits_ArgsType_ctor {
// The named object a source is for: slot 58 (vtable offset 0x1D0) gives its file name.
class TESWorldSpace {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk50();
    virtual void Unk51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();  // 58
};

// What the source points at: the named object at +0x08.
struct BGSTerrainManager {
    void* unk00;          // 00
    TESWorldSpace* pWorld;    // 08
};

// The source.
struct BGSTerrainNode {
    BGSTerrainManager* pManager;  // 00
};

// A pair of streams opened for a source: the source, two indices and the two streams.
struct ArgsType {
    BGSTerrainNode* source;   // 00
    int32_t index1;        // 08
    int32_t index2;        // 0C
    void* pNode;           // 10
    void* second;          // 18
};

void BGSTerrainUtils_BuildDiffuseTextureFileName(char* buffer, uint32_t size, const char* name, uint16_t index1, int16_t index2, uint32_t unk);  // the first path
void BGSTerrainUtils_BuildNormalTextureFileName(char* buffer, uint32_t size, const char* name, uint16_t index1, int16_t index2, uint32_t unk);  // the second path
void BSTextureDB_Request_char(const char* path, void** stream, bool read, void* unk1, uint32_t mode, uint32_t unk2, bool unk3,
                   bool unk4, bool unk5);  // opens a stream

// src: reasoned name (opens a source's two streams; the real name is not known yet).
// Records the source and indices, then opens the stream for each of the source's two paths.
ArgsType* BGSBtrDB_DBTraits_ArgsType_ctor(ArgsType* streams, BGSTerrainNode* apNode, int aiLevel, int16_t asCellX, int16_t asCellY)
{
    streams->source = apNode;
    streams->index1 = asCellX;
    streams->index2 = asCellY;
    streams->pNode = NULL;
    streams->second = NULL;
    TESWorldSpace* pworldSpace = apNode->pManager->pWorld;
    char name[0x104];
    BGSTerrainUtils_BuildDiffuseTextureFileName(name, sizeof(name), pworldSpace->GetFormEditorID(), asCellX, asCellY, aiLevel);
    BSTextureDB_Request_char(name, &streams->pNode, true, NULL, 3, 0, false, true, false);
    BGSTerrainUtils_BuildNormalTextureFileName(name, sizeof(name), pworldSpace->GetFormEditorID(), asCellX, asCellY, aiLevel);
    BSTextureDB_Request_char(name, &streams->second, true, NULL, 3, 0, false, false, false);
    return streams;
}
}   // namespace ns_BGSBtrDB_DBTraits_ArgsType_ctor

// @f4 0x1407b8950  shared/distantterrain/BGSTerrainChunk.cpp:598
namespace ns_BGSBtrDB_DBTraits_ArgsType_operator_assign {
struct Arg1;
struct BGSBtrDB_DBTraits_ArgsType;

struct Member10_Arg1
{
	char pEntry[0x8];
};

struct Member18_Arg1
{
	char pEntry[0x8];
};

struct Arg1
{
	unsigned __int64 pNode;
	unsigned int iCellX;
	unsigned int iCellY;
	Member10_Arg1 Diffuse;
	Member18_Arg1 Normal;
};

struct BGSBtrDB_DBTraits_ArgsType
{
	unsigned __int64 pNode;
	unsigned int iCellX;
	unsigned int iCellY;
	Member10_Object Diffuse;
	Member18_Object Normal;
};

void BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(void*, void*);

BGSBtrDB_DBTraits_ArgsType* BGSBtrDB_DBTraits_ArgsType_operator_assign(BGSBtrDB_DBTraits_ArgsType* apThis, Arg1* aRhs)
{
	apThis->pNode = aRhs->pNode;
	apThis->iCellX = aRhs->iCellX;
	apThis->iCellY = aRhs->iCellY;
	BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&apThis->Diffuse, &aRhs->Diffuse);
	BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&apThis->Normal, &aRhs->Normal);
	return apThis;
}
}   // namespace ns_BGSBtrDB_DBTraits_ArgsType_operator_assign

// @f4 0x1407b89a0  shared/distantterrain/BGSTerrainChunk.cpp:591
namespace ns_BGSBtrDB_DBTraits_ArgsType_WaitForTextures {
extern "C" void BSTextureDB_WaitFor(void* self, bool flag);
extern "C" char NoiseTextureHandle;

extern "C" void BGSBtrDB_DBTraits_ArgsType_WaitForTextures(void* self)
{
    BSTextureDB_WaitFor(reinterpret_cast<uint8_t*>(self) + 0x10, true);
    BSTextureDB_WaitFor(reinterpret_cast<uint8_t*>(self) + 0x18, true);
    BSTextureDB_WaitFor(&NoiseTextureHandle, true);
}
}   // namespace ns_BGSBtrDB_DBTraits_ArgsType_WaitForTextures

// @f4 0x1407b89e0  shared/distantterrain/BGSTerrainChunk.cpp:695
namespace ns_BGSBtrDB_DBTraits_Create {
// The module TLS index and the per-thread tag slot at .tls + 0x9c0.
extern unsigned tls_index;                    // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // per-thread tag  // src: PDB 1.10.155

extern const unsigned char BSStream_vftable[];       // BSStream vftable
extern unsigned char MemoryManager_Instance_cbuffer[];             // cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;                    // uiinitFence
extern unsigned char NoiseTextureHandle[];             // NoiseTextureHandle  // src: PDB 1.10.155

// BSResourceNiBinaryStream::BSResourceNiBinaryStream  // src: PDB 1.10.155
void BSResourceNiBinaryStream_ctor_BSTSmartPointer(void* stream, void* arpStream, bool a3, bool a4);
// NiStream::NiStream  // src: PDB 1.10.155
void NiStream_ctor(void* obj);
// BSTextureDB::WaitFor  // src: PDB 1.10.155
void BSTextureDB_WaitFor(const void* handle, bool wait);
// BSStream::Load  // src: PDB 1.10.155
bool BSStream_Load_char_NiBinaryStream(void* stream, const char* name, void* source);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, void* fence);
// MemoryManager::Allocate  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* pool, unsigned size, unsigned align, bool clear);
// BGSTerrainChunk::BGSTerrainChunk  // src: PDB 1.10.155
void* BGSTerrainChunk_ctor(void* chunk, void* node, void* stream, int cellX, int cellY);
// BGSTerrainManager::SetNeedsImmediateUpdate  // src: PDB 1.10.155
void BGSTerrainManager_SetNeedsImmediateUpdate(void* manager, const int* cellX, const int* cellY);
// BSTScatterTableBase::~BSTScatterTableBase  // src: PDB 1.10.155
void BSTScatterTableBase_dtor_NiObjectNET(void* map);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);
// NiStream::~NiStream  // src: PDB 1.10.155
void NiStream_dtor(void* obj);
// BSResourceNiBinaryStream::~BSResourceNiBinaryStream  // src: PDB 1.10.155
void BSResourceNiBinaryStream_dtor(void* obj);


namespace BSResource { struct Stream; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class U>
struct BSTSmartPointer
{
    T* pPtr;
};

// BGSBtrDB::DBTraits  // src: PC_PDB_2019 0x1407b89e0
struct BGSBtrDB
{
    struct DBTraits
    {
        // BGSBtrDB::DBTraits::ArgsType  // src: PDB 1.10.155
        struct ArgsType
        {
            BGSTerrainNode* pNode;   // 0x00
            int iCellX;              // 0x08
            int iCellY;              // 0x0C
            char Diffuse[8];         // 0x10
            char Normal[8];          // 0x18
        };                           // 0x20

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                           const char* apNameText,
                           const ArgsType& arArgs,
                           BGSTerrainChunk*& arResult);
    };
};

// BGSTerrainNode  // src: PDB 1.10.155


// NiStream with its BSStream base subobject  // src: PDB 1.10.155
struct BSStream
{
    const unsigned char* vftable;  // 0x000
    char pad[0x6F0];
    void* pObjectRefMap;           // 0x6F8
    void* spNodeReferences;         // 0x700
};                                 // 0x708

// BSResourceNiBinaryStream  // src: PDB 1.10.155
struct BinaryStreamObject
{
    char data[0x38];
};

// BSStreamObjectRefMap  // src: PDB 1.10.155
struct ObjectRefMap
{
    char pad[8];
    char mPol;
};

// Reference-counted stream node; the second vtable slot is DeleteThis.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;  // 0x08
};

// Saves the thread-local tag on entry; the caller restores it when done.
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x52; }
};

// BGSBtrDB::DBTraits::Create  // src: PC_PDB_2019 0x1407b89e0
void BGSBtrDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                                const char* apNameText,
                                const ArgsType& arArgs,
                                BGSTerrainChunk*& arResult)
{
    TagGuard guard;

    BinaryStreamObject nibinaryStream;
    BSStream kstream;
    BSResourceNiBinaryStream_ctor_BSTSmartPointer(&nibinaryStream, &arpStream, true, false);
    NiStream_ctor(&kstream);

    kstream.vftable = BSStream_vftable;
    kstream.spNodeReferences = nullptr;
    kstream.pObjectRefMap = nullptr;

    BSTextureDB_WaitFor(&arArgs.Diffuse, true);
    BSTextureDB_WaitFor(&arArgs.Normal, true);
    BSTextureDB_WaitFor(NoiseTextureHandle, true);

    if (BSStream_Load_char_NiBinaryStream(&kstream, apNameText, &nibinaryStream))
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
        BGSTerrainChunk* chunk = (BGSTerrainChunk*)mem;
        if (chunk != nullptr)
            chunk = (BGSTerrainChunk*)BGSTerrainChunk_ctor(chunk, arArgs.pNode, &kstream, arArgs.iCellX, arArgs.iCellY);
        arResult = chunk;

        BGSTerrainNode* node = chunk->pNode;
        chunk->bDoneLoading = true;

        int cellY = node->sBaseCellY;
        int cellX = node->sBaseCellX;
        BGSTerrainManager_SetNeedsImmediateUpdate(node->pManager, &cellX, &cellY);
    }

    void* pObjectRefMap = kstream.pObjectRefMap;
    kstream.vftable = BSStream_vftable;
    if (pObjectRefMap != nullptr)
    {
        BSTScatterTableBase_dtor_NiObjectNET(&((ObjectRefMap*)pObjectRefMap)->mPol);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pObjectRefMap, false);
    }
    NiRefObject* refObject = (NiRefObject*)kstream.spNodeReferences;
    kstream.pObjectRefMap = nullptr;
    if (refObject != nullptr && _InterlockedDecrement(&refObject->m_uiRefCount) == 0)
        refObject->DeleteThis();

    NiStream_dtor(&kstream);
    BSResourceNiBinaryStream_dtor(&nibinaryStream);

    etMemContextS = guard.saved;
}
}   // namespace ns_BGSBtrDB_DBTraits_Create

// @f4 0x1407b8be0  shared/distantterrain/BGSTerrainChunk.cpp:716
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BGSTerrainChunk_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BGSBtrDB_DBTraits_Destroy(void** arpChunk) {
    uint8_t* ptr = static_cast<uint8_t*>(arpChunk[0]);
    if (ptr != nullptr) {
        BGSTerrainChunk_dtor(ptr);
        HeapFree(ptr);
        arpChunk[0] = nullptr;
        return;
    }
    arpChunk[0] = nullptr;
}

// @f4 0x1407b8c60  shared/distantterrain/BGSTerrainChunk.cpp:723
// Always reports success.
bool BGSBtrDB_DBTraits_IsReleasable()
{
    return true;
}

// @f4 0x1407b8c70  shared/distantterrain/BGSTerrainChunk.cpp:766
namespace ns_BGSBtrDB_OutputCache {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSBtrDB[];
void BSResource_EntryQueue_Push_BGSTerrainChunk(__int64, __int64);
void BSResource_REntryCache_ForEach_lambda_5daafa0c(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

void BGSBtrDB_OutputCache(__int64 apStream, unsigned int auiMinReferences)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(apStream));
    v1004 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(auiMinReferences));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        BSResource_REntryCache_ForEach_lambda_5daafa0c((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
            v1029_in1 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 82688));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)127);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)127);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)9952);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                BSResource_EntryQueue_Push_BGSTerrainChunk((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace ns_BGSBtrDB_OutputCache

// @f4 0x1407b8d20  shared/distantterrain/BGSTerrainChunk.cpp:611
extern "C" void BSResource_GetLocationRoot(void* self, int32_t value);
extern "C" void* BSResource_EntryDB_BGSBtrDB_DBTraits_ctor(void* self);
extern "C" void BSResource_RegisterDBForExtension(uint32_t value, void* ptr);

extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtrDB;
extern "C" uint32_t BtrID_uiExt;

extern "C" void BGSBtrDB_InitSDM()
{
    uint64_t local;
    BSResource_GetLocationRoot(&local, 0);
    void* ptr = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    if (ptr == nullptr) {
        ptr = BSResource_EntryDB_BGSBtrDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtrDB);
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    BSResource_RegisterDBForExtension(BtrID_uiExt, BSTSingletonSDMBase_pinstanceS_BGSBtrDB);
}

// @f4 0x1407b8d80  shared/distantterrain/BGSTerrainChunk.cpp:621
namespace ns_BGSBtrDB_KillSDM {
extern "C" void BSResource_UnregisterDBExtension(uint32_t a, void* b);
extern "C" void BSResource_EntryBucketQueue_Process_lambda_ae42f537(void* self, void* p);
extern "C" uint32_t BtrID_uiExt;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

extern "C" void BGSBtrDB_KillSDM()
{
    uint8_t pDB[8];
    BSResource_UnregisterDBExtension(BtrID_uiExt, pDB);
    void* obj = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
    void* base = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    uint64_t count = 0x80;
    void* cur = (reinterpret_cast<uint8_t*>(base) + 0x100);
    void* end = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(cur) + 0x13600);
    do {
        BSResource_EntryBucketQueue_Process_lambda_ae42f537(end, &cur);
        --count;
    } while (count != 0);
    void* p = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    if (p != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(p, 0);
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB = nullptr;
    }
}
}   // namespace ns_BGSBtrDB_KillSDM

// @f4 0x1407b8f90  shared/distantterrain/BGSTerrainChunk.cpp:660
namespace ns_BGSBtrDB_Demand {
// src: PC_PDB_2019 0x1407b8f90

struct Context;

struct TESWorldSpace
{
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void unk32() = 0;
    virtual void unk33() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void* GetFormEditorID() = 0;
};

struct BGSTerrainManager
{
    void* unk00;
    TESWorldSpace* pWorld;
};

struct BGSTerrainNode
{
    BGSTerrainManager* pManager;
};

struct BSResource_EntryDB_BGSBtrDB_DBTraits
{
    uint64_t unk00;
    uint64_t m_toAddress;
    uint64_t m_toClass;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    void* table;
};

struct ParseState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    char buffer[0x104];
};

extern BSResource_EntryDB_BGSBtrDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

bool BSResource_IEntryDB_QCanRequestWait();
int32_t BGSBtrDB_Request(Context* context, BGSTerrainNode* request, uint32_t flags, uint16_t arg4, uint16_t arg5);
int32_t BSResource_EntryDB_BGSBtrDB_DBTraits_WaitFor(BSResource_EntryDB_BGSBtrDB_DBTraits* global, Context* context, uint32_t zero, int32_t code);
void BGSTerrainUtils_BuildMeshFileName(char* buffer, uint32_t size, void* resource, uint16_t arg4, uint16_t arg5, uint32_t flags);
void* BGSBtrDB_DBTraits_ArgsType_ctor(void* output, BGSTerrainNode* request, uint32_t flags, uint16_t arg4, uint16_t arg5);
void* BSResource_ID_ctor_char_BSResourceID(void* output, const char* text);
int32_t BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(void* table, const char* text, void* parsed, Context* context, bool flag, void* value);
void BGSBtrDB_DBTraits_ArgsType_dtor(void* output);
void BSResource_RHandleType_operator_assign_BGSTerrainChunk(Context* context, uint32_t zero);

struct BGSBtrDB
{
    static int32_t Demand(Context* context, BGSTerrainNode* request,
                          int flags, short arg4, short arg5);
};

int32_t BGSBtrDB::Demand(Context* arResult, BGSTerrainNode* apNode,
                        int aiLevel, short asCellX, short asCellY)
{
    uint16_t a4 = asCellX;
    uint32_t fl = aiLevel;
    BGSTerrainNode* req = apNode;
    Context* ctx = arResult;

    if (BSResource_IEntryDB_QCanRequestWait())
    {
        int32_t code = BGSBtrDB_Request(ctx, req, fl, a4, asCellY);
        if (code == 6)
            return BSResource_EntryDB_BGSBtrDB_DBTraits_WaitFor(BSTSingletonSDMBase_pinstanceS_BGSBtrDB, ctx, 0, code + 1);
        return code;
    }

    BGSTerrainManager* holder = req->pManager;
    TESWorldSpace* pworldSpace = holder->pWorld;
    void* resource = pworldSpace->GetFormEditorID();

    ParseState state;
    BGSTerrainUtils_BuildMeshFileName(state.buffer, 0x104, resource, a4, asCellY, fl);
    BSResource_EntryDB_BGSBtrDB_DBTraits* global = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    void* parsed = BGSBtrDB_DBTraits_ArgsType_ctor(&state.unk10, req, fl, a4, asCellY);
    void* key = BSResource_ID_ctor_char_BSResourceID(&state, state.buffer + 5);
    int32_t result = BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(&global->table, state.buffer + 5, key, ctx, false, parsed);
    BGSBtrDB_DBTraits_ArgsType_dtor(&state.unk10);
    if (result != 0)
        BSResource_RHandleType_operator_assign_BGSTerrainChunk(ctx, 0);
    return result;
}
}   // namespace ns_BGSBtrDB_Demand

// @f4 0x1407b9370  shared/distantterrain/BGSTerrainChunk.cpp:122
namespace ns_BGSTerrainChunk_dtor {
class NiTexture;          // src: PDB 1.10.155

// src: PDB 1.10.155 (NiPointer<T>: the engine's reference-counting pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0
};


namespace BSTextureDB
{
    struct DBTraits;   // src: PDB 1.10.155
}

namespace BSResource
{
    struct EntryBase   // src: PDB 1.10.155
    {
        unsigned char pad_0000[0x20];
    };

    class EntryDBBaseUtil   // src: PDB 1.10.155
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);   // 0x141b6e100
    };

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    };

    template <class T>
    class EntryQueue   // src: PDB 1.10.155
    {
    public:
        void Push(T* apEntry);         // 0x1400f06c0

        BSNonReentrantSpinLock Lock;   // 0
        T* pHead;                      // 8
        T** ppTail;                    // 0x10
    };

    template <class T, unsigned int N>
    class EntryBucketQueue   // src: PDB 1.10.155
    {
    public:
        EntryQueue<T> Buckets[N];      // 0
        volatile unsigned int uiStep;  // 0x600
    };

    template <class Traits>
    class EntryDB   // src: PDB 1.10.155
    {
    public:
        typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        unsigned char pad_00000[0x22700];
        EntryBucketQueue<EntryType, 64> ReleaseQueue;   // 0x22700
    };

    template <class T, class DB>
    class RHandleType   // src: PDB 1.10.155
    {
    public:
        T* pEntry;   // 0
    };
}

extern unsigned BGSTerrainChunk_iChunkCount;   // BGSTerrainChunk::iChunkCount (1.10.155 name)
extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;                        // texture database singleton
extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > NoiseTextureHandle;   // NoiseTextureHandle
extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > DetailNormalTextureHandle;   // DetailNormalTextureHandle

// src: PDB 1.10.155 (layout of BGSTerrainChunk)
class BGSTerrainChunk
{
public:
    ~BGSTerrainChunk();   // src: PC_PDB_2019 0x1407b9370

    BGSTerrainNode* pNode;                             // 0
    NiPointer<BSGeometry> spLandMesh;                  // 8
    NiPointer<BSMultiBoundNode> spWaterNode;           // 0x10
    NiPointer<BSMultiBoundNode> spNode;                // 0x18
    bool bDoneLoading;                                 // 0x20
    bool bAttached;                                    // 0x21
    bool bWaterAttached;                               // 0x22
    bool bPrepared;                                    // 0x23
};

// src: PDB 1.10.155 (BSResource::Entry<NiPointer<NiTexture>, ...>: one entry of the texture database)
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

// Drops one reference on a scene object; the object deletes itself when the count reaches zero.
// src: reasoned
static void ReleaseObject(NiRefObject* apObject)
{
    if (apObject)
        apObject->DecRefCount();
}

BGSTerrainChunk::~BGSTerrainChunk()
{
    spNode = 0;
    spLandMesh = 0;
    spWaterNode = 0;

    if (--BGSTerrainChunk_iChunkCount == 0)
    {
        if (NoiseTextureHandle.pEntry)
        {
            TextureEntry* pEntry = NoiseTextureHandle.pEntry;
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            NoiseTextureHandle.pEntry = 0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 63;
                uiIndex &= 0x3F;
                pDB->ReleaseQueue.Buckets[uiIndex].Push(pEntry);
            }
        }
        if (DetailNormalTextureHandle.pEntry)
        {
            TextureEntry* pEntry = DetailNormalTextureHandle.pEntry;
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            DetailNormalTextureHandle.pEntry = 0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 63;
                uiIndex &= 0x3F;
                pDB->ReleaseQueue.Buckets[uiIndex].Push(pEntry);
            }
        }
    }

    bAttached = false;

    ReleaseObject(spNode.m_pObject);
    ReleaseObject(spWaterNode.m_pObject);
    ReleaseObject(spLandMesh.m_pObject);
}
}   // namespace ns_BGSTerrainChunk_dtor

// @f4 0x1407b9510  shared/distantterrain/BGSTerrainChunk.cpp:406
namespace ns_BGSTerrainChunk_Attach {
extern __declspec(thread) uint32_t etMemContextS;
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern NiNode* BGSTerrainManager_spWaterNode;

struct AllocationContextScope
{
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct NiUpdateData
{
    float fTime;
    uint64_t pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
};

struct WaterNode;
struct BSMultiBoundNode;
struct SegmentData;
struct BSSubIndexTriShape;
struct NiObject;

class TESWorldSpace;


struct NiNode
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(BSMultiBoundNode* node, bool attach);
};

struct BSGeometry
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(void* node);
};

struct BSMultiBoundNode
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unk1e0();
    virtual void DetachChild(WaterNode* node);

    uint8_t data08[0x58];
    NiPoint3 m_kLocal_m_Translate;
};


struct BSSubIndexTriShape
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual SegmentData* GetSegmentData();
};

struct NiObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
};

struct WaterNode
{
    uint8_t unk00[0x60];
    NiPoint3 m_kLocal_m_Translate;
    uint8_t unk6c[0xbc];
    NiObject** m_kChildren_m_pBase;
    uint8_t SetGroup[4];
    uint16_t m_kChildren_m_usESize;
};

inline void CopyTranslate(WaterNode* apDest, const BSMultiBoundNode* apSource)
{
    apDest->m_kLocal_m_Translate = apSource->m_kLocal_m_Translate;
}


class BGSTerrainChunk
{
public:
    void Attach();

private:
    void Prepare();

public:
    BGSTerrainNode* pNode;
    BSGeometry* spLandMesh;
    WaterNode* spWaterNode;
    BSMultiBoundNode* spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

NiNode* BGSTerrainManager_GetLODLandRootForLevel(uint32_t index);
void NiAVObject_Update(void* object, NiUpdateData* request);
void BSGeometrySegmentData_EnableAllSegments(SegmentData* data);
void TESWaterSystem_AddLODWater(void* waterSystem, void* object, void* worldSpace, void* node,
                   void* boundNode, bool flag);

// src: PC_PDB_2019 0x1407b9510
void BGSTerrainChunk::Attach()
{
    AllocationContextScope scope;
    scope.Enter(0x52);

    if (bDoneLoading && !bAttached)
    {
        if (spNode)
        {
            NiNode* manager = BGSTerrainManager_GetLODLandRootForLevel((pNode->uiNodeState >> 21) & 0x3fc);
            manager->AttachChild(spNode, true);

            Prepare();

            NiUpdateData upd;
            upd.pCamera = 0;
            upd.unk10 = 0;
            upd.FadeNodeDepth = 0;
            upd.fTime = 0.0f;
            if (spLandMesh)
                NiAVObject_Update(spLandMesh, &upd);

            if (spWaterNode)
            {
                spNode->DetachChild(spWaterNode);
                CopyTranslate(spWaterNode, spNode);
                NiAVObject_Update(spWaterNode, &upd);

                for (uint32_t i = 0; i < spWaterNode->m_kChildren_m_usESize; ++i)
                {
                    void* waterObject = spWaterNode->m_kChildren_m_pBase[i]->IsTriShape();
                    BSSubIndexTriShape* psegmentedWaterGeom = spWaterNode->m_kChildren_m_pBase[i]->IsSubIndexTriShape();
                    if (psegmentedWaterGeom)
                        BSGeometrySegmentData_EnableAllSegments(psegmentedWaterGeom->GetSegmentData());
                    TESWaterSystem_AddLODWater(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, waterObject, pNode->pManager->pWorld,
                                  BGSTerrainManager_spWaterNode, spWaterNode, true);
                    NiAVObject_Update(BGSTerrainManager_spWaterNode, &upd);
                }
                bWaterAttached = true;
            }

            NiNode* manager2 = BGSTerrainManager_GetLODLandRootForLevel(
                (pNode->uiNodeState >> 21) & 0x3fc);
            NiAVObject_Update(manager2, &upd);
            bAttached = true;
        }
        spLandMesh->UpdateWorldData(nullptr);
    }

    scope.Leave();
}
}   // namespace ns_BGSTerrainChunk_Attach

// @f4 0x1407b9740  shared/distantterrain/BGSTerrainChunk.cpp:322
namespace ns_BGSTerrainChunk_OnLoadFinished {
extern "C" void BGSTerrainManager_SetNeedsImmediateUpdate(void* self, int* a, int* b);

class BGSTerrainNode;

extern "C" void BGSTerrainChunk_OnLoadFinished(BGSTerrainChunk* self)
{
    self->bDoneLoading = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self->pNode);
    int v30 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x4A));
    int v38 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x48));
    void* inner = *reinterpret_cast<void**>(p);
    BGSTerrainManager_SetNeedsImmediateUpdate(inner, &v38, &v30);
}
}   // namespace ns_BGSTerrainChunk_OnLoadFinished

// @f4 0x1407b9780  shared/distantterrain/BGSTerrainChunk.cpp:352
namespace ns_BGSTerrainChunk_Detach {
class BSMultiBoundNode;
class NiAVObject;
class NiNode;

// src: RTTI. Only the slots this unit calls are named; the rest keep their vtable index.
class NiObject {
public:
    virtual ~NiObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual NiAVObject* IsGeometry();   // returns the object as the type water LOD removal takes
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction60();
};

class NiAVObject : public NiObject {
};

// src: RTTI; DetachChild slot src: modding community
class NiNode : public NiAVObject {
public:
    virtual void DetachChild(NiAVObject* child);

    uint8_t unk08[0x128 - 0x08];
    NiAVObject** m_kChildren_m_pBase;      // NiTObjectArray<NiPointer<NiAVObject>> data
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
    uint16_t m_kChildren_m_usESize;
};

class BSMultiBoundNode : public NiNode {
};

// src: RTTI
class TESWaterSystem {
public:
    void RemoveLODWater(NiAVObject* water, NiNode* lodRoot, BSMultiBoundNode* waterNode);
};

// src: PC_PDB_2019 (class name)
class BGSTerrainNode {
public:
    // LOD level (bits 23-30) times 4: the cell size of this node's level (4, 8, 16 or 32).
    uint32_t GetLODCellSize() const { return (uiNodeState >> 21) & 0x3fc; }

    BGSTerrainManager* pManager;
    uint8_t unk08[0x40 - 0x08];
    uint32_t uiNodeState;
};

extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;   // TESWaterSystem::pinstanceS
extern NiNode* BGSTerrainManager_spWaterNode;
extern NiNode* BGSTerrainManager_spLODLandRoot;

NiNode* BGSTerrainManager_GetLODLandRootForLevel(uint32_t level);   // BGSTerrainManager::GetLODObjectRootForLevel

// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019
class BGSTerrainChunk {
public:
    void Detach();

    BGSTerrainNode* pNode;
    BSGeometry* spLandMesh;
    BSMultiBoundNode* spWaterNode;
    NiAVObject* spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

// src: PC_PDB_2019 0x1407b9780
void BGSTerrainChunk::Detach()
{
    MemoryContextScope context(82);
    if ((spNode || spLandMesh) && pNode && pNode->pManager && BGSTerrainManager_spLODLandRoot) {
        BGSTerrainManager_GetLODLandRootForLevel(pNode->GetLODCellSize())->DetachChild(spNode);
    }
    if (spWaterNode && bWaterAttached) {
        for (uint32_t i = 0; i < spWaterNode->m_kChildren_m_usESize; ++i) {
            NiAVObject* water = spWaterNode->m_kChildren_m_pBase[i]->IsGeometry();
            BSTSingletonSDMBase_pinstanceS_TESWaterSystem->RemoveLODWater(water, BGSTerrainManager_spWaterNode, spWaterNode);
        }
        bAttached = false;
        bWaterAttached = false;
    } else {
        bAttached = false;
    }
    context.Restore();
}
}   // namespace ns_BGSTerrainChunk_Detach

// @f4 0x1407b98a0  shared/distantterrain/BGSTerrainChunk.cpp:376
namespace ns_BGSTerrainChunk_GetTexture {
struct TypeInfo;
extern TypeInfo BSLightingShaderProperty_ms_RTTI;
struct EntryData {
    void* field00; void* field08; void* field10; void* field18;
    void* field20; void* field28; void* field30; void* field38;
    void* field40; void* first; void* second;
};
struct BSShaderProperty {
    virtual void Method0();
    virtual void Method1();
    virtual TypeInfo* GetRTTI();
    void* field08; void* m_kName; void* m_spControllers; void* pExtra;
    void* field28; void* ulFlags; void* kRenderPassList; void* kDebugRenderPassList;
    void* pFadeNode; void* pEffectData; EntryData* pMaterial;
};
struct Owner {
    void* field000;
    void* field008;
    void* m_kName;
    void* m_spControllers;
    void* pExtra;
    void* m_pkParent;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* m_spCollisionObject;
    void* m_uFlags;
    void* uiUserData;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    BSShaderProperty* entry;
};
    struct BGSTerrainChunk { void* pNode; Owner* spLandMesh;
    void* GetTexture(int index);
};
void* BGSTerrainChunk::GetTexture(int aTexType)
{
    Owner* owner = this->spLandMesh;
    if (owner) {
        BSShaderProperty* psp = owner->entry;
        if (psp && psp->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) {
            if (aTexType == ::BGSTerrainChunk::CHUNK_TEXTURE_DIFFUSE)
                return psp->pMaterial->first;
            return psp->pMaterial->second;
        }
    }
    return 0;
}
}   // namespace ns_BGSTerrainChunk_GetTexture

// @f4 0x1407b9910  shared/distantterrain/BGSTerrainChunk.cpp:298
namespace ns_BGSTerrainChunk_UpdateMultiBoundVisibility {
class NiCamera;
// addr: 0x1407b9910
// src: PC_PDB_2019 0x1407b9910
// src: reasoned name

struct Entry;
struct Key
{
    void* kCullProc;
    void* pCamera;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry* apEntry) throw();

struct Sub;

struct Item
{
    Sub* __this;
};

struct ItemArray
{
    void BSResource_EntryBucketQueue_Process_lambda_ae42f537(Item* apItem) throw();
};

struct Find
{
    Key* aFunctor;
    Entry** h;
};

struct Lock
{
    void BSResource_REntryCache_ForEach_lambda_b7836572(Find* apFunctor) throw();
};


struct Queue
{
    void* pItems[3];
    void BSResource_EntryQueue_Push_BGSTerrainChunk(Entry* apEntry) throw();
};

struct Sub
{
    uint8_t pad00[0x80];
    Lock kLock;
    uint8_t pad01[0x13600 - 0x80 - sizeof(Lock)];
    ItemArray kItems;
};

struct LocalDb
{
    uint8_t pad00[0x13700];
    Queue kQueues[128];
    volatile uint32_t uiIndex;
};

extern LocalDb* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

void BGSTerrainChunk_UpdateMultiBoundVisibility(void* apFirst, void* apSecond)
{
    Key functor;
    functor.kCullProc = apSecond;
    functor.pCamera = apFirst;
    Item kItem;
    Sub* pSub = (Sub*)(BSTSingletonSDMBase_pinstanceS_BGSBtrDB->pad00 + 0x100);
    kItem.__this = pSub;
    for (uint32_t i = 0; i < 128; i++)
    {
        pSub->kItems.BSResource_EntryBucketQueue_Process_lambda_ae42f537(&kItem);
    }
    Entry* pEntry = 0;
    Find kFind;
    kFind.aFunctor = &functor;
    kFind.h = &pEntry;
    ((Lock*)(BSTSingletonSDMBase_pinstanceS_BGSBtrDB->pad00 + 0x180))->BSResource_REntryCache_ForEach_lambda_b7836572(&kFind);
    Entry* pFound = pEntry;
    if (pFound)
    {
        LocalDb* pDB = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pFound))
        {
            uint32_t uiPrev = pDB->uiIndex + 127;
            uint64_t uiSlot = uiPrev & 127;
            ((Queue*)&((void**)pDB)[uiSlot * 3 + 0x26e0])->BSResource_EntryQueue_Push_BGSTerrainChunk(pFound);
        }
    }
}
}   // namespace ns_BGSTerrainChunk_UpdateMultiBoundVisibility

// @f4 0x1407b99e0  shared/distantterrain/BGSTerrainChunk.cpp:312
namespace ns_BGSTerrainChunk_AttachWater {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSBtrDB[];
void BSResource_EntryQueue_Push_BGSTerrainChunk(__int64, __int64);
void BSResource_REntryCache_ForEach_lambda_2c828c22(__int64, __int64);
void BSResource_EntryBucketQueue_Process_lambda_ae42f537(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

struct EntryQueue
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct LocalDB
{
    uint8_t pad0[0x13700];
    EntryQueue maQueues[128];
    uint32_t field_14300;
};

void BGSTerrainChunk_AttachWater(bool abSet)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v_lh2;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char releaseEntryAction;
    __int64 v1057;
    __int64 v1062;

    v1003 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
    bool flag = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)79360);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        BSResource_EntryBucketQueue_Process_lambda_ae42f537((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
    v1023 = (__int64)((__int64)&flag);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    BSResource_REntryCache_ForEach_lambda_2c828c22((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
        v1042 = (__int64)(v1040);
        releaseEntryAction = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1042));
        if (releaseEntryAction != (unsigned char)0) {
            LocalDB* pDB = (LocalDB*)v1041;
            v1057 = (__int64)(v1040);
            uint32_t uNext = pDB->field_14300 + 0x7f;
            uint32_t uSlot = uNext ^ (uNext & ~0x7fu);
            v1062 = (__int64)((__int64)&pDB->maQueues[uSlot]);
            BSResource_EntryQueue_Push_BGSTerrainChunk((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace ns_BGSTerrainChunk_AttachWater

// @f4 0x1407b9ab0  shared/distantterrain/BGSTerrainChunk.cpp:535
namespace ns_BGSTerrainChunk_SetMapMode {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSBtrDB[];
void BSResource_EntryQueue_Push_BGSTerrainChunk(__int64, __int64);
void BSResource_REntryCache_ForEach_lambda_c5b4623b(__int64, __int64);
void BSResource_EntryBucketQueue_Process_lambda_ae42f537(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

struct EntryQueue
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct LocalDB
{
    uint8_t pad0[0x13700];
    EntryQueue maQueues[128];
    uint32_t field_14300;
};

void BGSTerrainChunk_SetMapMode(bool abSet)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v_lh2;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char releaseEntryAction;
    __int64 v1057;
    __int64 v1062;

    v1003 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
    bool functor = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)79360);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        BSResource_EntryBucketQueue_Process_lambda_ae42f537((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
    v1023 = (__int64)((__int64)&functor);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    BSResource_REntryCache_ForEach_lambda_c5b4623b((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB));
        v1042 = (__int64)(v1040);
        releaseEntryAction = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1042));
        if (releaseEntryAction != (unsigned char)0) {
            LocalDB* pDB = (LocalDB*)v1041;
            v1057 = (__int64)(v1040);
            uint32_t uNext = pDB->field_14300 + 0x7f;
            uint32_t uSlot = uNext ^ (uNext & ~0x7fu);
            v1062 = (__int64)((__int64)&pDB->maQueues[uSlot]);
            BSResource_EntryQueue_Push_BGSTerrainChunk((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace ns_BGSTerrainChunk_SetMapMode

// @f4 0x1407b9b80  shared/distantterrain/BGSTerrainChunk.cpp:775
namespace ns_BGSTerrainChunk_GetManagerChunkCount {
class BGSTerrainChunk;

struct TerrainCountResult
{
    BGSTerrainManager* pManager;
    uint32_t uiCount;
};

struct TerrainCountContext
{
    TerrainCountResult* aFunctor;
    EntryBase** h;
};

struct QueueBucket
{
    void* slots[3];
};

struct TerrainManagerCache
{
    uint8_t pad00[0x180];
    uint8_t lock[0x13580];
    QueueBucket Buckets[128];
    volatile unsigned int uiStep;
};

extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(void* bucket, void* entry);

extern TerrainManagerCache* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

void BSResource_REntryCache_ForEach_lambda_e8842704(void* lock, void* params);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* entry);

class BGSTerrainChunk
{
public:
    static unsigned int GetManagerChunkCount(BGSTerrainManager* apManager);
};

// src: PC_PDB_2019 0x1407b9b80
unsigned int BGSTerrainChunk::GetManagerChunkCount(BGSTerrainManager* apManager)
{
    TerrainCountResult terrainCountFunc;
    terrainCountFunc.pManager = apManager;
    terrainCountFunc.uiCount = 0;

    EntryBase* entry = 0;

    TerrainCountContext context;
    context.aFunctor = &terrainCountFunc;
    context.h = &entry;

    BSResource_REntryCache_ForEach_lambda_e8842704(BSTSingletonSDMBase_pinstanceS_BGSBtrDB->lock, &context);

    EntryBase* foundEntry = entry;
    if (foundEntry != 0)
    {
        TerrainManagerCache* cache = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(foundEntry))
        {
            unsigned int step = cache->uiStep + 127U;
            BSResource_EntryQueue_Push_BGSTerrainChunk(&cache->Buckets[static_cast<size_t>(step) & 127U], foundEntry);
        }
    }

    return terrainCountFunc.uiCount;
}
}   // namespace ns_BGSTerrainChunk_GetManagerChunkCount

// @f4 0x1407b9c30  shared/distantterrain/BGSTerrainChunk.cpp:462

extern "C" void BGSTerrainChunk_Hide(BGSTerrainChunk* self)
{
    void* p = self->spLandMesh;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vt[0x168 / 8])(p, true);
    }
    void* q = self->spWaterNode;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vt[0x168 / 8])(q, true);
    }
}

// @f4 0x1407b9c80  shared/distantterrain/BGSTerrainChunk.cpp:468
namespace ns_BGSTerrainChunk_Show {
struct Obj {
    void* vtable;
};

struct BGSTerrainChunk {
    uint64_t pNode;
    Obj* spLandMesh;
    Obj* spWaterNode;
};

extern "C" void BGSTerrainChunk_Show(BGSTerrainChunk* self)
{
    Obj* a = self->spLandMesh;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        typedef void (*Fn)(Obj*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[0x168 / 8]);
        fn(a, 0);
    }
    Obj* b = self->spWaterNode;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        typedef void (*Fn)(Obj*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[0x168 / 8]);
        fn(b, 0);
    }
}
}   // namespace ns_BGSTerrainChunk_Show

// @f4 0x1407b9cd0  shared/distantterrain/BGSTerrainChunk.cpp:147
namespace ns_BGSTerrainChunk_AllocateStaticData {
extern void* NoiseTextureHandle;
extern void* DetailNormalTextureHandle;

void* BGSTerrainUtils_GetLandNoiseTextureFileName();
void* BGSTerrainUtils_GetLandDetailNormalTextureFileName();
void BSTextureDB_Request_char(void*, void*, bool, int, int, int, uint8_t, uint8_t, bool);

void BGSTerrainChunk_AllocateStaticData()
{
    if (NoiseTextureHandle == 0) {
        BSTextureDB_Request_char(BGSTerrainUtils_GetLandNoiseTextureFileName(), &NoiseTextureHandle, true, 0, 0, 0, 0, 0, true);
    }
    if (DetailNormalTextureHandle == 0) {
        BSTextureDB_Request_char(BGSTerrainUtils_GetLandDetailNormalTextureFileName(), &DetailNormalTextureHandle, true, 0, 0, 0, 0, 0, true);
    }
}
}   // namespace ns_BGSTerrainChunk_AllocateStaticData

// @f4 0x1407b9d60  shared/distantterrain/BGSTerrainChunk.cpp:168
class NiTexture;
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T, class Args> class Entry;
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };

template <class E> class EntryQueue {
public:
    void Push(E* entry);

private:
    long lock;
    E* head;
    E** tail;
};

typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;

template <> class EntryDB<BSTextureDB::DBTraits> {
public:
    unsigned int GetReadQueue() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x22d00);
    }

    EntryQueue<TextureEntry>* GetReleaseQueues()
    {
        return reinterpret_cast<EntryQueue<TextureEntry>*>(reinterpret_cast<char*>(this) + 0x22700);
    }
};
}

extern BSResource::TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
    void Reset()
    {
        E* oldEntry = entry;
        if (oldEntry) {
            DB* database = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            entry = nullptr;
            if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(oldEntry))) {
                const unsigned int& previous = database->GetReadQueue() + 63;
                database->GetReleaseQueues()[previous % 64].Push(oldEntry);
            }
        }
    }

private:
    E* entry;
};
}

extern BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> NoiseTextureHandle;
extern BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> DetailNormalTextureHandle;


// src: PC_PDB_2019 0x1407b9d60
void BGSTerrainChunk::DeallocateStaticData(bool abShutdown)
{
    if (abShutdown) {
        NoiseTextureHandle.Reset();
        DetailNormalTextureHandle.Reset();
    }
}

// @f4 0x1407ba2a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainChunk_lambda_b4b86094_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainChunk_lambda_b4b86094_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainChunk_lambda_b4b86094_operator_call

// @f4 0x1407ba320  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainChunk_lambda_32e8b5a0_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainChunk_lambda_32e8b5a0_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainChunk_lambda_32e8b5a0_operator_call

// @f4 0x1407ba3b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainChunk_lambda_be9071b3_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSTerrainChunk_lambda_be9071b3_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSTerrainChunk_lambda_be9071b3_operator_call

// @f4 0x1407ba400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainChunk_lambda_be9071b3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerrainChunk_lambda_be9071b3_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTerrainChunk_lambda_be9071b3_helper_func_cdecl

// @f4 0x1407ba480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainChunk_lambda_6b1579d7_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTerrainChunk_lambda_6b1579d7_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerrainChunk_lambda_6b1579d7_operator_call

// @f4 0x1407ba4a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainChunk_lambda_6b1579d7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSTerrainChunk_lambda_6b1579d7_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerrainChunk_lambda_6b1579d7_helper_func_cdecl

// @f4 0x1407ba5c0  bsresource/BSResourceEntryDB.h:1160
void BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* apA, void* apB);
void BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* apA, void* apB, void* apC);

void BGSTerrainChunk_lambda_b7836572_operator_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_operator_assign_BGSTerrainChunk(apThis[1], apB);
	BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call(apThis[0], apA, apThis[1]);
}

// @f4 0x1407ba620  bsresource/BSResourceEntryDB.h:1160
namespace ns_BGSTerrainChunk_lambda_2c828c22_operator_call {
struct ObjectPair {
    void* aFunctor;
    void* h;
};

extern void BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* object, void* value);
extern void* BGSBtrDB_AttachWaterFunctor_operator_call(void* first, void* key, void* second);

void* BGSTerrainChunk_lambda_2c828c22_operator_call(ObjectPair* object, void* aKey, void* apEntry) {
    BSResource_RHandleType_operator_assign_BGSTerrainChunk(object->h, apEntry);
    return BGSBtrDB_AttachWaterFunctor_operator_call(object->aFunctor, aKey, object->h);
}
}   // namespace ns_BGSTerrainChunk_lambda_2c828c22_operator_call

// @f4 0x1407ba680  bsresource/BSResourceEntryDB.h:1160
namespace ns_BGSTerrainChunk_lambda_c5b4623b_operator_call {
struct lambda_c5b4623b { char pad00[0x8]; layout::BSResource_RHandleType_Entry_BGSTerrainChunk* h; };   // the members used here

void BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* first, void* second);

uint32_t BGSTerrainChunk_lambda_c5b4623b_operator_call(lambda_c5b4623b* self, void* aKey, void* apEntry)
{
    BSResource_RHandleType_operator_assign_BGSTerrainChunk(self->h, apEntry);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerrainChunk_lambda_c5b4623b_operator_call

// @f4 0x1407ba6c0  bsresource/BSResourceEntryDB.h:1160
namespace ns_BGSTerrainChunk_lambda_5daafa0c_operator_call {
struct Database;
struct RecordSet;
struct RecordQuery;
struct RecordData;

// Pair of the database and the record set it fills.
struct RecordWriter
{
    Database* aFunctor;
    RecordSet* h;  // 0x08

    void BGSTerrainChunk_lambda_5daafa0c_operator_call(RecordQuery* query, RecordData* data);
};

void BSResource_RHandleType_operator_assign_BGSTerrainChunk(RecordSet* records, RecordData* data);
void BGSBtrDB_OutputModelInfoFunctor_operator_call(Database* database, RecordQuery* query, RecordSet* records);

// Adds the data to the record set, then stores the set in the database for the query.
void RecordWriter::BGSTerrainChunk_lambda_5daafa0c_operator_call(RecordQuery* aKey, RecordData* apEntry)
{
    BSResource_RHandleType_operator_assign_BGSTerrainChunk(h, apEntry);
    BGSBtrDB_OutputModelInfoFunctor_operator_call(aFunctor, aKey, h);
}
}   // namespace ns_BGSTerrainChunk_lambda_5daafa0c_operator_call

// @f4 0x1407ba720  bsresource/BSResourceEntryDB.h:1160
namespace ns_BGSTerrainChunk_lambda_e8842704_operator_call {
struct CountTerrainChunkFunc { const BGSTerrainManager* pManager; unsigned int uiCount; };   // the members used here
struct BSResource_Entry { char pad00[0x20]; BGSTerrainChunk* Data; };   // the members used here
struct RHandleType { BSResource_Entry* pEntry; };   // the members used here
struct lambda_e8842704 { CountTerrainChunkFunc* aFunctor; RHandleType* h; };   // the members used here

uint64_t BSResource_RHandleType_operator_assign_BGSTerrainChunk(RHandleType*, uint64_t);

uint32_t BGSTerrainChunk_lambda_e8842704_operator_call(lambda_e8842704* self, uint64_t aKey, uint64_t apEntry)
{
    RHandleType* value1 = self->h;
    BSResource_RHandleType_operator_assign_BGSTerrainChunk(value1, apEntry);
    RHandleType* value3 = self->h;
    CountTerrainChunkFunc* value4 = self->aFunctor;
    BSResource_Entry* value5 = value3->pEntry;
    BGSTerrainChunk* value6 = value5->Data;
    if (!(value6 == 0)) {
        BGSTerrainNode* value7 = value6->pNode;
        if (!(value7 == 0)) {
            const BGSTerrainManager* value8 = value4->pManager;
            BGSTerrainManager* value9 = value7->pManager;
            if (!(value9 != value8)) {
                value4->uiCount = (value4->uiCount + 1);
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerrainChunk_lambda_e8842704_operator_call

// @f4 0x1407ba780  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB {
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

extern uint32_t BSResource_REntryCache_deadbeef_BGSTerrainChunk;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_BGSTerrainChunk(void* self, const BSResource::ID& arID);
extern void BSResource_REntryCache_RemoveTombstones_BGSTerrainChunk(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_BGSTerrainChunk(void* self, const BSResource::ID& arID, void* sentinel);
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

    void AcquireReadCtrl(uint32_t& spins) {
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
// src: PC_PDB_2019 0x1407ba780
Entry* REntryCache::Acquire(const ID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        AcquireReadCtrl(uiSpins.n);
        Entry** ppresult = BSResource_REntryCache_Search_BGSTerrainChunk(this, arID, &BSResource_REntryCache_deadbeef_BGSTerrainChunk);
        if (ppresult) {
            Entry* pFound = *ppresult;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_BGSTerrainChunk);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_BGSTerrainChunk(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BGSTerrainChunk(this);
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
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BGSTerrainChunk) {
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
}   // namespace ns_BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB

// @f4 0x1407bab10  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_2694c30d {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;


template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};


class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace anon {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor_BSResourceEntryDB(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones_BGSTerrainChunk(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor_BSResourceEntryDB(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSTerrainChunk*,
    BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_BGSTerrainChunk;

namespace anon {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits::TEntry** appTable, uint32_t auiTableSize, CacheTraits::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407bab10
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_BGSTerrainChunk);
        if (ppSlot) {
            TEntry* pentry = *ppSlot;
            uint32_t isTombstone = (pentry == &BSResource_REntryCache_deadbeef_BGSTerrainChunk);
            if (!isTombstone && pentry) {
                pentry->Ctrl.Increment();
                pResult = pentry;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BGSTerrainChunk(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t ui = 0; ui < TableSize; ++ui) {
                TEntry* pOld = ppTable[ui];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_BGSTerrainChunk) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_2694c30d

// @f4 0x1407baed0  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_AttachWaterFunctor {
struct Resource;
struct ResourceKey;
struct ResourceIndex;
struct ResourceDatabase
{
    ResourceIndex* Index()
    {
        return reinterpret_cast<ResourceIndex*>(reinterpret_cast<char*>(this) + 0x80);
    }
};

struct ReleaseQueue
{
    uint32_t Lock;
    Resource* pHead;
    Resource** ppTail;
};

struct ReleaseBuckets
{
    ReleaseQueue buckets[128];
    volatile uint32_t step;
};

struct ResourceManager
{
    ReleaseBuckets& Releases()
    {
        return *reinterpret_cast<ReleaseBuckets*>(reinterpret_cast<char*>(this) + 0x13700);
    }
};

struct Lookup
{
    const ResourceKey* aFunctor;
    Resource** h;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
void BSResource_REntryCache_ForEach_lambda_2c828c22(ResourceIndex* index, const Lookup* lookup);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push_BGSTerrainChunk(ReleaseQueue* queue, Resource* resource);

void BSResource_EntryDBBase_CachedForEach_AttachWaterFunctor(ResourceDatabase* database, const ResourceKey* aFunctor)
{
    Resource* result = 0;
    Lookup lookup = { aFunctor, &result };
    BSResource_REntryCache_ForEach_lambda_2c828c22(database->Index(), &lookup);
    Resource* resource = result;
    if (resource)
    {
        ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
        {
            ReleaseBuckets& releases = manager->Releases();
            uint32_t previousBucket = releases.step + 127;
            previousBucket &= 127;
            BSResource_EntryQueue_Push_BGSTerrainChunk(&releases.buckets[previousBucket], resource);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_AttachWaterFunctor

// @f4 0x1407baf50  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_CountTerrainChunkFunc {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t Value; };
struct LookupRequest { const ResourceKey& aFunctor; Resource*& h; };
struct DeferredQueue { uint32_t Lock; Resource* pHead; Resource** ppTail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
void BSResource_REntryCache_ForEach_lambda_e8842704(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push_BGSTerrainChunk(DeferredQueue* queue, Resource* resource);

struct BSResource_EntryDBBase {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_BGSBtoDB(const ResourceKey& key);
};

void BSResource_EntryDBBase::BSResource_EntryDBBase_CachedForEach_BGSBtoDB(const ResourceKey& aFunctor) {
    Resource* h = 0;
    LookupRequest request = {aFunctor, h};
    BSResource_REntryCache_ForEach_lambda_e8842704(&index, &request);
    Resource* found = h;
    if (found) {
        ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push_BGSTerrainChunk(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_CountTerrainChunkFunc

// @f4 0x1407bafd0  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtrDB_OutputModelInfoFunctor {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t Value; };
struct LookupRequest { const ResourceKey& aFunctor; Resource*& h; };
struct DeferredQueue { uint32_t Lock; Resource* pHead; Resource** ppTail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
void BSResource_REntryCache_ForEach_lambda_5daafa0c(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push_BGSTerrainChunk(DeferredQueue* queue, Resource* resource);

struct BSResource_EntryDBBase {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_BGSBtoDB(const ResourceKey& key);
};

void BSResource_EntryDBBase::BSResource_EntryDBBase_CachedForEach_BGSBtoDB(const ResourceKey& aFunctor) {
    Resource* h = 0;
    LookupRequest request = {aFunctor, h};
    BSResource_REntryCache_ForEach_lambda_5daafa0c(&index, &request);
    Resource* found = h;
    if (found) {
        ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push_BGSTerrainChunk(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtrDB_OutputModelInfoFunctor

// @f4 0x1407bb050  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtrDB_SetMapModeFunctor {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t Value; };
struct LookupRequest { const ResourceKey& aFunctor; Resource*& h; };
struct DeferredQueue { uint32_t Lock; Resource* pHead; Resource** ppTail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
void BSResource_REntryCache_ForEach_lambda_c5b4623b(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push_BGSTerrainChunk(DeferredQueue* queue, Resource* resource);

struct BSResource_EntryDBBase {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_SetMapModeFunctor(const ResourceKey& key);
};

void BSResource_EntryDBBase::BSResource_EntryDBBase_CachedForEach_SetMapModeFunctor(const ResourceKey& aFunctor) {
    Resource* h = 0;
    LookupRequest request = {aFunctor, h};
    BSResource_REntryCache_ForEach_lambda_c5b4623b(&index, &request);
    Resource* found = h;
    if (found) {
        ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push_BGSTerrainChunk(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtrDB_SetMapModeFunctor

// @f4 0x1407bb0d0  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtrDB_UpdateMultiBoundVisibilityFunctor {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t Value; };
struct LookupRequest { const ResourceKey& aFunctor; Resource*& h; };
struct DeferredQueue { uint32_t Lock; Resource* pHead; Resource** ppTail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
void BSResource_REntryCache_ForEach_lambda_b7836572(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push_BGSTerrainChunk(DeferredQueue* queue, Resource* resource);

struct BSResource_EntryDBBase {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_BGSBtoDB(const ResourceKey& key);
};

void BSResource_EntryDBBase::BSResource_EntryDBBase_CachedForEach_BGSBtoDB(const ResourceKey& aFunctor) {
    Resource* h = 0;
    LookupRequest request = {aFunctor, h};
    BSResource_REntryCache_ForEach_lambda_b7836572(&index, &request);
    Resource* found = h;
    if (found) {
        ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push_BGSTerrainChunk(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtrDB_UpdateMultiBoundVisibilityFunctor

// @f4 0x1407bb150  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_e8842704 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_e8842704(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void AcquireReadCtrl() {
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

void BSResource_REntryCache::WithReadLock(void* arFunctor) {
    AcquireReadCtrl();
    BSResource_REntryCache_ForEachImpl_lambda_e8842704(this, arFunctor);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_e8842704

// @f4 0x1407bb200  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_2c828c22 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_2c828c22(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void AcquireReadCtrl() {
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

void BSResource_REntryCache::WithReadLock(void* arFunctor) {
    AcquireReadCtrl();
    BSResource_REntryCache_ForEachImpl_lambda_2c828c22(this, arFunctor);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_2c828c22

// @f4 0x1407bb2b0  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_5daafa0c {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_5daafa0c(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void AcquireReadCtrl() {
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

void BSResource_REntryCache::WithReadLock(void* arFunctor) {
    AcquireReadCtrl();
    BSResource_REntryCache_ForEachImpl_lambda_5daafa0c(this, arFunctor);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_5daafa0c

// @f4 0x1407bb360  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_b7836572 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_b7836572(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void AcquireReadCtrl() {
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

void BSResource_REntryCache::WithReadLock(void* arFunctor) {
    AcquireReadCtrl();
    BSResource_REntryCache_ForEachImpl_lambda_b7836572(this, arFunctor);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_b7836572

// @f4 0x1407bb410  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_c5b4623b {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_c5b4623b(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void AcquireReadCtrl() {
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

void BSResource_REntryCache::WithReadLock(void* arFunctor) {
    AcquireReadCtrl();
    BSResource_REntryCache_ForEachImpl_lambda_c5b4623b(this, arFunctor);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_c5b4623b

// @f4 0x1407bb4c0  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_e8842704 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct BSResource_Entry {
    uint8_t unknown00[0xc];
    volatile long Ctrl;
};

struct BSResource_REntryCache {
    uint64_t unknown00;
    BSResource_Entry** ppTable;
    uint32_t TableSize;
};

struct BGSTerrainNode {
    void* pManager;
};

struct BGSTerrainChunk {
    BGSTerrainNode* pNode;
};

struct VisitSource {
    uint8_t unknown00[0x20];
    BGSTerrainChunk* Data;
};

struct BSResource_RHandleType {
    VisitSource* pEntry;
};

struct KeyCounter {
    void* pManager;
    uint32_t uiCount;
};

struct CountingVisitContext {
    KeyCounter* aFunctor;
    BSResource_RHandleType* h;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline BSResource_Entry* TryAcquire(BSResource_Entry* object)
{
    uint32_t flags = object->Ctrl;
    BSResource_Entry* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->Ctrl, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSTerrainChunk(BSResource_RHandleType* extra, BSResource_Entry* object);
extern BSResource_Entry BSResource_REntryCache_deadbeef_BGSTerrainChunk;

// src: reasoned name (acquires each loaded element, visits it, and counts the visits whose source object has the counter's key)
void CountAcquiredStatefulObjects(BSResource_REntryCache* objects, CountingVisitContext* arFunctor)
{
    for (uint32_t ui = 0; ui < objects->TableSize; ++ui) {
        BSResource_Entry* object = objects->ppTable[ui];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSTerrainChunk && TryAcquire(object)) {
            BSResource_RHandleType_operator_assign_BGSTerrainChunk(arFunctor->h, objects->ppTable[ui]);
            KeyCounter* counter = arFunctor->aFunctor;
            BGSTerrainChunk* holder = arFunctor->h->pEntry->Data;
            if (holder && holder->pNode && holder->pNode->pManager == counter->pManager)
                ++counter->uiCount;
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_e8842704

// @f4 0x1407bb5c0  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_2c828c22 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct BSResource_REntryCache {
    uint64_t unknown00;
    StatefulObject** ppTable;
    uint32_t TableSize;
};

struct VisitContext {
    void* aFunctor;
    void* h;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* extra, StatefulObject* object);
uint32_t BGSBtrDB_AttachWaterFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_BGSTerrainChunk;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(BSResource_REntryCache* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t ui = 0; ui < objects->TableSize; ++ui) {
        if (result != 1)
            break;
        StatefulObject* object = objects->ppTable[ui];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSTerrainChunk && TryAcquire(object)) {
            StatefulObject* current = objects->ppTable[ui];
            BSResource_RHandleType_operator_assign_BGSTerrainChunk(arFunctor->h, current);
            result = BGSBtrDB_AttachWaterFunctor_operator_call(arFunctor->aFunctor, current, arFunctor->h);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_2c828c22

// @f4 0x1407bb6b0  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_5daafa0c {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct BSResource_REntryCache {
    uint64_t unknown00;
    StatefulObject** ppTable;
    uint32_t TableSize;
};

struct VisitContext {
    void* aFunctor;
    void* h;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* extra, StatefulObject* object);
uint32_t BGSBtrDB_OutputModelInfoFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_BGSTerrainChunk;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(BSResource_REntryCache* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t ui = 0; ui < objects->TableSize; ++ui) {
        if (result != 1)
            break;
        StatefulObject* object = objects->ppTable[ui];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSTerrainChunk && TryAcquire(object)) {
            StatefulObject* current = objects->ppTable[ui];
            BSResource_RHandleType_operator_assign_BGSTerrainChunk(arFunctor->h, current);
            result = BGSBtrDB_OutputModelInfoFunctor_operator_call(arFunctor->aFunctor, current, arFunctor->h);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_5daafa0c

// @f4 0x1407bb7a0  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_b7836572 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct BSResource_REntryCache {
    uint64_t unknown00;
    StatefulObject** ppTable;
    uint32_t TableSize;
};

struct VisitContext {
    void* aFunctor;
    void* h;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* extra, StatefulObject* object);
uint32_t BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_BGSTerrainChunk;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(BSResource_REntryCache* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t ui = 0; ui < objects->TableSize; ++ui) {
        if (result != 1)
            break;
        StatefulObject* object = objects->ppTable[ui];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSTerrainChunk && TryAcquire(object)) {
            StatefulObject* current = objects->ppTable[ui];
            BSResource_RHandleType_operator_assign_BGSTerrainChunk(arFunctor->h, current);
            result = BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call(arFunctor->aFunctor, current, arFunctor->h);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_b7836572

// @f4 0x1407bb890  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_c5b4623b {
struct BSResource_Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;
};

struct ResourceSlotTable {
    void* unk00;
    BSResource_Entry** slots;
    uint32_t slotCount;

    void CopyLoadedResources(ResourceSlotTable* target);
};

inline uint32_t AtomicCompareExchange(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern BSResource_Entry BSResource_REntryCache_deadbeef_BGSTerrainChunk;
extern void BSResource_RHandleType_operator_assign_BGSTerrainChunk(BSResource_Entry** dest, BSResource_Entry* resource);

// src: reasoned name
void ResourceSlotTable::CopyLoadedResources(ResourceSlotTable* arFunctor)
{
    for (uint32_t ui = 0; ui < slotCount; ++ui) {
        BSResource_Entry* resource = slots[ui];
        if (resource && resource != &BSResource_REntryCache_deadbeef_BGSTerrainChunk) {
            BSResource_Entry* acquired = 0;
            uint32_t flags = resource->Ctrl;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange(&resource->Ctrl, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                BSResource_RHandleType_operator_assign_BGSTerrainChunk(arFunctor->slots, slots[ui]);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_c5b4623b

// @f4 0x1407bb960  bscore/bstintrusiverbtree.h:45
// src: PDB 1.10.155 name BSTIntrusiveRBTree::Iterate; description (ours): finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x1407bb9d0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_ae42f537 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t fields[0x18];
    BSResource_Entry* pNext;
};

struct Owner {
    void* __this;
};

struct BSResource_EntryQueue {
    uint32_t Lock;
    uint32_t reserved;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[128];
    uint32_t uiStep;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(void* context, BSResource_Entry* node, uint32_t index);

inline bool TakeHead(BSResource_EntryQueue* slot, BSResource_Entry*& taken)
{
    BSResource_Entry* head = slot->pHead;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->pHead = head->pNext;
    head->pNext = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_ae42f537(BSResource_EntryBucketQueue* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->uiStep;
    } while (_InterlockedCompareExchange(&ring->uiStep, (index + 1) & 0x7f, index) != static_cast<long>(index));

    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(bucket, node);
        if (found && bucket->pHead == 0) {
            bucket->ppTail = &bucket->pHead;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(aFunctor->__this, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_ae42f537

// @f4 0x1407bbac0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* ptemp = (*arpParent)->right;
    if (ptemp->IsRed()) {
        ptemp->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        ptemp = (*arpParent)->right;
    }
    TreeNode* outer = ptemp->right;
    TreeNode* ptempChild0 = ptemp->left;
    if ((!ptempChild0 || ptempChild0->IsBlack()) && (!outer || outer->IsBlack())) {
        ptemp->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            ptempChild0->SetBlack();
            ptemp->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_RightLeft(arpTreeRoot, ptemp);
            ptemp = (*arpParent)->right;
        }
        ptemp->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (ptemp->right)
            ptemp->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_LeftRight

// @f4 0x1407bbc00  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_RightLeft {
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_RightLeft(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* ptemp = (*arpParent)->left;
    if (ptemp->IsRed()) {
        ptemp->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        ptemp = (*arpParent)->left;
    }
    TreeNode* outer = ptemp->left;
    TreeNode* ptempChild0 = ptemp->right;
    if ((!ptempChild0 || ptempChild0->IsBlack()) && (!outer || outer->IsBlack())) {
        ptemp->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            ptempChild0->SetBlack();
            ptemp->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_LeftRight(arpTreeRoot, ptemp);
            ptemp = (*arpParent)->left;
        }
        ptemp->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (ptemp->left)
            ptemp->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSTerrainChunk_BGSBtrDB_512_RightLeft(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_RightLeft

// @f4 0x1407bbd40  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSTerrainChunk_BGSBtrDB_512_LeftRight(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* puncle = node->m_right;
    if (puncle != 0 && (unsigned char)(puncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        puncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1407bbe90  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSTerrainChunk_BGSBtrDB_512_RightLeft(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* puncle = node->m_left;
    if (puncle != 0 && (unsigned char)(puncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        puncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1407bbfe0  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNode {
    uintptr_t KeyHigh;
    uintptr_t KeyLow;
    TaggedTreeNode* pLeft;
    TaggedTreeNode* pRight;
    uintptr_t ppRoot;
    uintptr_t ParentAndBlack;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pnewRotationRoot = node->pRight;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->ParentAndBlack & ~colorMask);
    TaggedTreeNode* middle = pnewRotationRoot->pLeft;

    pnewRotationRoot->pLeft = node;
    node->ParentAndBlack &= colorMask;
    node->ParentAndBlack |= reinterpret_cast<uintptr_t>(pnewRotationRoot);
    node->pRight = middle;
    if (middle) {
        middle->ParentAndBlack &= colorMask;
        middle->ParentAndBlack |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pnewRotationRoot;
    } else if (parent->pLeft == node) {
        parent->pLeft = pnewRotationRoot;
    } else {
        parent->pRight = pnewRotationRoot;
    }

    pnewRotationRoot->ParentAndBlack &= colorMask;
    pnewRotationRoot->ParentAndBlack |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x1407bc050  bscore/bstintrusiverbtree.h:436
namespace ns_RotateTreeRightWithParentTagAt28 {
struct StreamRequest   // the members used here
{
    char pad00[0x10];
    StreamRequest* pLeft;   // 0x10
    StreamRequest* pRight;   // 0x18
    char pad20[0x8];
    unsigned __int64 ParentAndBlack;   // 0x28
};

// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, StreamRequest* node) {
    StreamRequest* pnewRotationRoot = node->pLeft;
    const uintptr_t oldParentAndColor = node->ParentAndBlack;
    StreamRequest* moved = pnewRotationRoot->pRight;
    pnewRotationRoot->pRight = node;
    node->ParentAndBlack = (node->ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(pnewRotationRoot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node->pLeft = moved;
    if (moved) {
        StreamRequest* child = moved;
        child->ParentAndBlack = (child->ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    StreamRequest* replacement = pnewRotationRoot;
    StreamRequest* original = node;
    if (!parent) {
        *root = reinterpret_cast<uintptr_t>(replacement);
    } else if (parent[3] == reinterpret_cast<uintptr_t>(original)) {
        parent[3] = reinterpret_cast<uintptr_t>(replacement);
    } else {
        parent[2] = reinterpret_cast<uintptr_t>(replacement);
    }
    pnewRotationRoot->ParentAndBlack = (pnewRotationRoot->ParentAndBlack & 1) | oldParent;
}
}   // namespace ns_RotateTreeRightWithParentTagAt28

// @f4 0x1407bc0c0  bsresource/bsresourcestreamer.h:24
namespace ns_BSResource_StreamRequestGetStreamKey_BGSTerrainChunk {
// Hands out a value.  src: reasoned name
struct StreamBase {
    virtual void Unknown00();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void* DoGetKey() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct BSResource_Entry {
    char unknown000[0x10];
    StreamBase* pStream;

    void* BSResource_StreamRequestGetStreamKey_BGSTerrainChunk();
};

// The part's value, or null when there is no part.
void* BSResource_Entry::BSResource_StreamRequestGetStreamKey_BGSTerrainChunk()
{
    return pStream ? pStream->DoGetKey() : 0;
}
}   // namespace ns_BSResource_StreamRequestGetStreamKey_BGSTerrainChunk

// @f4 0x1407bc0e0  VC/type_traits:1790
// Returns the object it was handed unchanged.
void* std_move_BGSTerrainChunk(void* object)
{
    return object;
}

// @f4 0x1407bc0f0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BGSTerrainChunk {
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

void* BSTObjectArena_ctor_BGSTerrainChunk(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BGSTerrainChunk

// @f4 0x1407bc1a0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_BGSTerrainChunk {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*, const BSResource::ID&);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_BGSTerrainChunk(void* apArg1, const BSResource::ID& arNameID)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1, arNameID);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BGSTerrainChunk

// @f4 0x1407bc200  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BGSBtrDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BGSBtrDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x14280];
    Base1() { BSResource_EntryDBBase_ctor_BGSBtrDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x14380);
    BSTSingletonSDMBase_pinstanceS_BGSBtrDB = b ? (Derived*)((char*)b - 0x14380) : 0;
    vtbl = BSResource_EntryDB_BGSBtrDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_ctor

// @f4 0x1407bc270  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BGSBtrDB {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_2(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor_BGSTerrainChunk(void* streamer);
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
    uint8_t raw[0x13500];
    Streamer() { BSResource_Streamer_ctor_BGSTerrainChunk(this); }
};

struct EntryDBBase {
    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    uint8_t bAllowDeadLoadSkipping;
    uint8_t pad0d[0x73];
    REntryCache kCache;
    uint8_t padA8[0x58];
    Streamer EStreamer;
    Queue ReleaseQueue_Buckets[128];
    uint32_t ReleaseQueue_uiStep;

    EntryDBBase();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1407bc270
EntryDBBase::EntryDBBase()
    : pRootLocation(0), ResourcePriorityBase(8), bAllowDeadLoadSkipping(0), ReleaseQueue_uiStep(0)
{
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ctor_BGSBtrDB

// @f4 0x1407bc370
void BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainChunk(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSTerrainChunk(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainChunk(apThis);
	return apThis;
}

// @f4 0x1407bc390  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainChunk {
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

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk(Ring* r, BSResource_StreamerTraits_StreamRequest* e);

struct BSTLocklessQueue_ObjQueueBase {
    BSResource_StreamerTraits_StreamRequest ObjectA[512];
    Ring Queued;
    Ring Free;

    BSTLocklessQueue_ObjQueueBase();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
BSTLocklessQueue_ObjQueueBase::BSTLocklessQueue_ObjQueueBase() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk(&Free, &ObjectA[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainChunk

// @f4 0x1407bc570  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char QueueA[0x2000];
    uint32_t uiQueueStart;
    char unknown2004[0x7c];
    uint32_t uiQueueFetched;
    char unknown2084[0x7c];
    uint32_t uiQueueEnd;
    char unknown2104[0x7c];
    uint32_t uiQueueAlloced;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSTerrainChunk();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSTerrainChunk()
{
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return this;
}

// @f4 0x1407bc5b0  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_BGSTerrainChunk {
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
}   // namespace ns_BSResource_REntryCache_ctor_BGSTerrainChunk

// @f4 0x1407bc630  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_BGSTerrainChunk {
class NiTexture;
class BSFixedString {public: BSFixedString();const char* data;};
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits,class DB> struct EntryDBTraits {struct CArgs {typename Traits::ArgsType UserArgs;BSFixedString NameText;};};
template<class Data,class Args> class Entry;
template<class EntryType,class DB> class RHandleType {public: RHandleType():pEntry(0){} EntryType* pEntry;};
}
namespace BSTextureDB {struct DBTraits;}
namespace BGSBtrDB {
struct DBTraits {
    struct ArgsType {
        ArgsType():pNode(0),iCellX(0),iCellY(0){}
        BGSTerrainNode* pNode;
        int iCellX,iCellY;
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse,Normal;
    };
};
}
class LockFreeEntryMap {public: LockFreeEntryMap();unsigned char queueState[0xc400];};
class BSNonReentrantSpinLock {public: BSNonReentrantSpinLock():uiLock(0){} unsigned int uiLock;};
extern unsigned int BSResource_Streamer_deadbeef_BGSTerrainChunk;
namespace BSResource {
template<class Handle,int Capacity> struct StreamerTraits {
    struct __declspec(align(64)) StreamRequest {
        StreamRequest():KeyHigh(~0ULL),KeyLow(~0ULL),pLeft(0),pRight(0),ppRoot(0),ParentAndFlags(0),ppTable(0),pEntry(0){}
        uint64_t KeyHigh,KeyLow;
        StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;
        uint64_t ParentAndFlags;
        StreamRequest** ppTable;
        void* pEntry;
    };
};
template<class T> class BSTAtomicValue {public: BSTAtomicValue(T a_value = 0):value(a_value){} T value;};
template<class Handle,int Capacity> class Streamer {
public:
    typedef typename StreamerTraits<Handle,Capacity>::StreamRequest StreamRequest;
    typedef EntryDBTraits<BGSBtrDB::DBTraits,EntryDB<BGSBtrDB::DBTraits> >::CArgs Args;
    Streamer();
    StreamRequest* pTableA[1024];
    LockFreeEntryMap Queue;
    Args CArgsA[Capacity];
    BSNonReentrantSpinLock SchedProtect;
    StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest* pRoot;StreamRequest* pLowest;StreamRequest* pTombstone;
    unsigned int TableActive;
};
// src: PC_PDB_2019 0x1407bc630
template<> Streamer<RHandleType<Entry<BGSTerrainChunk*,EntryDBTraits<BGSBtrDB::DBTraits,EntryDB<BGSBtrDB::DBTraits> >::CArgs>,EntryDB<BGSBtrDB::DBTraits> >,512>::Streamer() {
    pRoot=0;
    pTombstone=reinterpret_cast<StreamRequest*>(&BSResource_Streamer_deadbeef_BGSTerrainChunk);
    pLowest=0;
    TableActive=0;
    RescheduleSearchRequest.KeyHigh=0;
    RescheduleSearchRequest.KeyLow=0;
    memset(pTableA,0,sizeof(pTableA));
}
}
}   // namespace ns_BSResource_Streamer_ctor_BGSTerrainChunk

// @f4 0x1407bc750  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_ArgsType {
// Copies a record from the source into the destination, detaching the source's
// two owned pointers as it goes.

extern "C" void* BSFixedString_ctor_2(void* destination, const void* source);

struct ArgsType {
    void* pNode;         // +0x00
    uint32_t iCellX;    // +0x08
    uint32_t iCellY;    // +0x0c
    void* Diffuse;        // +0x10  transferred and cleared in the source
    void* Normal;        // +0x18  transferred and cleared in the source
};

struct BSResource_EntryDBTraits_CArgs {
    void* UserArgs_pNode;         // +0x00
    uint32_t UserArgs_iCellX;    // +0x08
    uint32_t UserArgs_iCellY;    // +0x0c
    void* UserArgs_Diffuse;        // +0x10
    void* UserArgs_Normal;        // +0x18
    void* NameText;        // +0x20  filled by the handle-copy call
};

BSResource_EntryDBTraits_CArgs* BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_ArgsType(BSResource_EntryDBTraits_CArgs* self, const void* aNameText, ArgsType* arUserArgs)
{
    self->UserArgs_pNode = arUserArgs->pNode;
    self->UserArgs_iCellX = arUserArgs->iCellX;
    self->UserArgs_iCellY = arUserArgs->iCellY;

    void* a = arUserArgs->Diffuse;
    arUserArgs->Diffuse = nullptr;
    self->UserArgs_Diffuse = a;

    void* b = arUserArgs->Normal;
    arUserArgs->Normal = nullptr;
    self->UserArgs_Normal = b;

    BSFixedString_ctor_2(&self->NameText, aNameText);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_ArgsType

// @f4 0x1407bc7a0  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_BGSTerrainChunk {
// BSFixedString copy construction.  // src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

// Query arguments for a terrain chunk entry.
struct CArgs
{
    void* pNode;        // BGSTerrainNode*
    int iCellX;
    int iCellY;
    void* Diffuse;      // texture entry handle
    void* Normal;       // texture entry handle
    BSFixedString NameText;
};

// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs copy constructor  // src: PDB 1.10.155
CArgs* BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_BGSTerrainChunk(CArgs* self, CArgs* arRhs)
{
    self->pNode = arRhs->pNode;
    self->iCellX = arRhs->iCellX;
    self->iCellY = arRhs->iCellY;
    void* diffuse = arRhs->Diffuse;
    arRhs->Diffuse = nullptr;
    self->Diffuse = diffuse;
    void* normal = arRhs->Normal;
    arRhs->Normal = nullptr;
    self->Normal = normal;
    BSFixedString_ctor_2(&self->NameText, &arRhs->NameText);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_BGSTerrainChunk

// @f4 0x1407bc7f0  bsresource/BSResourceEntryDB.h:432
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_BGSTerrainChunk_2 {
struct BSResource_EntryDBTraits_CArgs;

struct BSResource_EntryDBTraits_CArgs
{
	unsigned __int64 UserArgs_pNode;
	unsigned __int64 u8;
	unsigned __int64 UserArgs_Diffuse;
	unsigned __int64 UserArgs_Normal;
	Member20_Object NameText;
};

void BSFixedString_ctor(void*);

BSResource_EntryDBTraits_CArgs* BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_BGSTerrainChunk_2(BSResource_EntryDBTraits_CArgs* apThis)
{
	apThis->UserArgs_pNode = 0;
	apThis->u8 = 0;
	apThis->UserArgs_Diffuse = 0;
	apThis->UserArgs_Normal = 0;
	BSFixedString_ctor(&apThis->NameText);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtrDB_BGSTerrainChunk_2

// @f4 0x1407bc8d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BGSTerrainChunk {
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
void BSTObjectArena_dtor_BGSTerrainChunk(BSTObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_dtor_BGSTerrainChunk

// @f4 0x1407bca30  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_dtor {
extern const void* BSResource_EntryDB_BGSBtrDB_DBTraits_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern void BSResource_EntryDBBase_EmptyLoadQueue_BGSBtrDB(void* database);
extern void BSResource_EntryBucketQueue_Process_lambda_ae42f537(void* queue, void** database);
extern void BSFixedString_dtor(void* string);
extern void BGSBtrDB_DBTraits_ArgsType_dtor(void* entry);
extern void BSResource_REntryCache_Clear_BGSTerrainChunk(void* entries);
extern void BSResource_DAP_Deallocate(void* allocation);
extern void BSResource_IEntryDB_dtor(void* database);
struct BtrDatabaseEntry { void* key; void* resource; void* owner; void* state; void* name; };
// src: RTTI BSResource::EntryDB<BGSBtrDB::DBTraits>; reasoned destructor name.
void DestroyBtrResourceEntryDatabase(void* database)
{
    char* state = static_cast<char*>(database) + 0x100;
    *static_cast<const void**>(database) = BSResource_EntryDB_BGSBtrDB_DBTraits_vftable;
    BSResource_EntryDBBase_EmptyLoadQueue_BGSBtrDB(state);
    {
    void* context = state;
    unsigned __int64 remaining = 128;
    do {
        BSResource_EntryBucketQueue_Process_lambda_ae42f537(state + 0x13600, &context);
    } while (--remaining);
    }
    BSTSingletonSDMBase_pinstanceS_BGSBtrDB = 0;
    BtrDatabaseEntry* entry = reinterpret_cast<BtrDatabaseEntry*>(state + 0x13500);
    for (int index = 511; index >= 0; --index) {
        --entry;
        BSFixedString_dtor(&entry->name);
        BGSBtrDB_DBTraits_ArgsType_dtor(entry);
    }
    BSResource_REntryCache_Clear_BGSTerrainChunk(state + 0x80);
    BSResource_DAP_Deallocate(*reinterpret_cast<void**>(state + 0x88));
    BSResource_IEntryDB_dtor(database);
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_dtor

// @f4 0x1407bcaf0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BGSBtrDB {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BGSBtrDB_DBTraits_ArgsType_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear_BGSTerrainChunk(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

struct BSResource_EntryDBBase {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* ECache_ppTable;
};

extern "C" void BSResource_EntryDBBase_dtor_BGSBtrDB(BSResource_EntryDBBase* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x13500;
    int edi = 0x1ff;
    do {
        rbx -= 0x28;
        BSFixedString_dtor(rbx + 0x20);
        BGSBtrDB_DBTraits_ArgsType_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSResource_REntryCache_Clear_BGSTerrainChunk(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* rcx = self->ECache_ppTable;
    BSResource_DAP_Deallocate(rcx);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BGSBtrDB

// @f4 0x1407bcba0  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_BGSTerrainChunk {
class BSResource_REntryCache {
public:
    uint8_t pad0[0x8];
    void* ppTable;
};

void BSResource_REntryCache_Clear_BGSTerrainChunk(BSResource_REntryCache* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BGSTerrainChunk(BSResource_REntryCache* object)
{
    BSResource_REntryCache_Clear_BGSTerrainChunk(object);
    BSResource_DAP_Deallocate(object->ppTable);
}
}   // namespace ns_BSResource_REntryCache_dtor_BGSTerrainChunk

// @f4 0x1407bcbc0  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_BGSTerrainChunk {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSTerrainChunk(this, apEntry);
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

struct EntryDBMgr {
    uint64_t aHeader[9952];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

struct BSResource_RHandleType {
    EntryNode* pEntry;
    ~BSResource_RHandleType();
};

// src: PC_PDB_2019 0x1407bcbc0
BSResource_RHandleType::~BSResource_RHandleType() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSTerrainChunk

// @f4 0x1407bcc20  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_BGSTerrainChunk {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BGSBtrDB_DBTraits_ArgsType_dtor(void* self);

extern "C" void BSResource_Streamer_dtor_BGSTerrainChunk(uint8_t* self)
{
    uint8_t* p = self + 0x13400;
    int count = 0x1ff;
    do {
        p -= 0x28;
        BSFixedString_dtor(p + 0x20);
        BGSBtrDB_DBTraits_ArgsType_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BGSTerrainChunk

// @f4 0x1407bcd20  bsresource/BSResourceEntryDB.h:442
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSBtrDB {
struct Object {
    uint8_t pad0[0x20];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void BGSBtrDB_DBTraits_ArgsType_dtor(Object* obj);

void BSResource_EntryDBTraits_CArgs_dtor_BGSBtrDB(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x20));
    BGSBtrDB_DBTraits_ArgsType_dtor(obj);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSBtrDB

// @f4 0x1407bcd70  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct BSLightingShaderProperty {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    BSLightingShaderProperty* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSLightingShaderProperty_operator_assign(RefCell42a* self, BSLightingShaderProperty* apObject)
{
    BSLightingShaderProperty* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x1407bcdb0  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BGSTerrainChunk {
// src: PC_PDB_2019 0x1407bcdb0

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4960];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>::operator=(Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBtrDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSTerrainChunk

// @f4 0x1407bce30  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSBtrDB {
struct Arg1;
struct BSResource_EntryDBTraits_CArgs;

struct Member10_Arg1
{
	char pEntry[0x8];
};

struct Member18_Arg1
{
	char pEntry[0x8];
};

struct Member20_Arg1
{
	char pData[0x8];
};

struct Arg1
{
	unsigned __int64 UserArgs_pNode;
	unsigned int UserArgs_iCellX;
	unsigned int UserArgs_iCellY;
	Member10_Arg1 UserArgs_Diffuse;
	Member18_Arg1 UserArgs_Normal;
	Member20_Arg1 NameText;
};

struct BSResource_EntryDBTraits_CArgs
{
	unsigned __int64 UserArgs_pNode;
	unsigned int UserArgs_iCellX;
	unsigned int UserArgs_iCellY;
	Member10_Object UserArgs_Diffuse;
	Member18_Object UserArgs_Normal;
	Member20_Object NameText;
};

void BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(void*, void*);
void BSFixedString_operator_assign(void*, void*);

BSResource_EntryDBTraits_CArgs* BSResource_EntryDBTraits_CArgs_operator_assign_BGSBtrDB(BSResource_EntryDBTraits_CArgs* apThis, Arg1* arRhs)
{
	apThis->UserArgs_pNode = arRhs->UserArgs_pNode;
	apThis->UserArgs_iCellX = arRhs->UserArgs_iCellX;
	apThis->UserArgs_iCellY = arRhs->UserArgs_iCellY;
	BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&apThis->UserArgs_Diffuse, &arRhs->UserArgs_Diffuse);
	BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&apThis->UserArgs_Normal, &arRhs->UserArgs_Normal);
	BSFixedString_operator_assign(&apThis->NameText, &arRhs->NameText);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSBtrDB

// @f4 0x1407bd010  shared/distantterrain/BGSTerrainChunk.cpp:235
namespace ns_BGSBtrDB_AttachWaterFunctor_operator_call {
struct BSResource_RHandleType;
struct BSResource_Entry;
struct BGSTerrainChunk;
struct AttachWaterFunctor;
struct BSMultiBoundNode;
struct NiObject;
struct BGSTerrainNode;
struct BGSTerrainManager;

struct BSResource_RHandleType
{
    BSResource_Entry* pEntry;
};

struct BSResource_Entry
{
    uint8_t pad0[0x20];
    BGSTerrainChunk* Data;
};

struct BGSTerrainChunk
{
    BGSTerrainNode* pNode;
    uint8_t pad8[0x8];
    BSMultiBoundNode* spWaterNode;
    uint8_t pad18[0x9];
    unsigned char bAttached;
    unsigned char bWaterAttached;
};

struct AttachWaterFunctor
{
    unsigned char bAttach;
};

struct BSMultiBoundNode
{
    uint8_t pad0[0x128];
    void* m_kChildren_m_pBase;
    uint8_t pad130[0x4];
    unsigned short m_kChildren_m_usESize;
};

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();
};

struct BGSTerrainNode
{
    BGSTerrainManager* pManager;
};

struct BGSTerrainManager
{
    uint8_t pad0[0x8];
    void* pWorld;
};

struct NiUpdateData
{
    float fTime;
    uint8_t pad4[0x4];
    void* pCamera;
    void* m10;
    int FadeNodeDepth;
};

extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
class NiNode;
extern NiNode* BGSTerrainManager_spWaterNode;
void* TESWaterSystem_AddLODWater(void*, void*, void*, void*, void*, unsigned char);
void* TESWaterSystem_RemoveLODWater(void*, void*, void*, void*);
void* NiAVObject_Update(void*, void*);

int BGSBtrDB_AttachWaterFunctor_operator_call(AttachWaterFunctor* apThis, void* __formal, BSResource_RHandleType* aHandle)
{
    BGSTerrainChunk* pchunk = aHandle->pEntry->Data;
    if (pchunk != 0)
    {
        BSMultiBoundNode* pwaterNode = pchunk->spWaterNode;
        if (((pwaterNode != 0 && pchunk->bWaterAttached != apThis->bAttach) && pchunk->bAttached != 0) && pwaterNode->m_kChildren_m_usESize != 0)
        {
            NiUpdateData upd;
            for (unsigned int i = 0; i < (unsigned int)pwaterNode->m_kChildren_m_usESize; i++)
            {
                NiObject* sub = (NiObject*)(((void**)pwaterNode->m_kChildren_m_pBase)[i]);
                void* result = sub->IsTriShape();
                if (apThis->bAttach != 0)
                {
                    TESWaterSystem_AddLODWater(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, result, pchunk->pNode->pManager->pWorld, BGSTerrainManager_spWaterNode, pwaterNode, 1);
                    upd.fTime = 0;
                    upd.pCamera = 0;
                    upd.m10 = 0;
                    upd.FadeNodeDepth = 0;
                    NiAVObject_Update(BGSTerrainManager_spWaterNode, &upd);
                }
                else
                {
                    TESWaterSystem_RemoveLODWater(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, result, BGSTerrainManager_spWaterNode, pwaterNode);
                }
            }
            (&pchunk->bWaterAttached)[0] = apThis->bAttach;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSBtrDB_AttachWaterFunctor_operator_call

// @f4 0x1407bd190  shared/distantterrain/BGSTerrainChunk.cpp:735
namespace ns_BGSBtrDB_OutputModelInfoFunctor_operator_call {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);


struct Node
{
    virtual void Dummy00();
    virtual void DeleteThis();             // slot 1
    uint32_t m_uiRefCount;                      // 0x08
    char pad0c[4];
    char name[0x5c];                    // 0x10
    float m_kLocal_m_fScale;                        // 0x6c
};

struct BGSTerrainChunk
{
    char pad00[0x18];
    Node* spNode;               // 0x18
};

struct Outer
{
    char pad00[0x20];
    BGSTerrainChunk* Data;             // 0x20
};


const char* BSFixedString_QString(const void* name);
void NiBinaryStream_PutS(void* target, void* text);


struct BGSBtrDB_OutputModelInfoFunctor
{
    void* pStream;                       // 0x00
    char cTextLine[0x184];                   // 0x08
    uint32_t uiMinReferences;                 // 0x18c

    int BGSBtrDB_OutputModelInfoFunctor_operator_call(void* unused, Outer** pOuter);
};

int BGSBtrDB_OutputModelInfoFunctor::BGSBtrDB_OutputModelInfoFunctor_operator_call(void* unused, Outer** aHandle)
{
    Node* node = (*aHandle)->Data->spNode;
    if (node)
        _InterlockedIncrement((long*)&node->m_uiRefCount);
    if ((uint32_t)node->m_uiRefCount > uiMinReferences)
    {
        const char* pnodename = BSFixedString_QString(node->name);
        FormatTextBuffer(cTextLine, 0x184, "\t%4u\t%s\t%.02f\r\n", node->m_uiRefCount, pnodename ? pnodename : "unnamed node", (double)node->m_kLocal_m_fScale);
        if (pStream)
            NiBinaryStream_PutS(pStream, cTextLine);
    }
    if (AtomicDecrement((long*)&node->m_uiRefCount) == 0)
        node->DeleteThis();
    return BSContainer::Continue;
}
}   // namespace ns_BGSBtrDB_OutputModelInfoFunctor_operator_call

// @f4 0x1407bd250  shared/distantterrain/BGSTerrainChunk.cpp:192
namespace ns_BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call {

// What the refresh visitor captures: the shader data and the object whose position (+0xA0) is used.
struct GeometryRefreshCapture {
    void* kCullProc;    // 00
    char* pCamera;    // 08
};

// A node with two geometry pieces (+0x10 and +0x18) and the object that decides whether they show (+0x00).
struct BGSTerrainChunk {
    void* pNode;      // 00
    char unk08[0x08]; // 08
    char* spWaterNode;     // 10
    char* spNode;      // 18
};

// The item being visited: its node at +0x20.
struct GeometryRefreshItem {
    char unk00[0x20];             // 00
    BGSTerrainChunk* Data;    // 20
};

extern void* BSShaderManager_St;  // the shader manager

bool BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(void* owner);                                                       // whether the pieces show
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(void* manager, char* geometry, NiPoint3* position, void* shader);  // refreshes a piece

// Sets the draw state of a geometry piece (+0x140 -> +0x18 -> +0x10).
inline void GeometryRefreshSetState(char* geometry, uint32_t state)
{
    char* properties = *reinterpret_cast<char**>(geometry + 0x140);
    *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(properties + 0x18) + 0x10) = state;
}

// src: reasoned name (a capturing visitor; the real name is not known yet).
// For an item's node: when its owner says the pieces show, resets each piece's draw state and refreshes it at the
// captured object's position; otherwise marks each piece hidden (state 2). Keeps visiting.
uint32_t BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call(GeometryRefreshCapture* capture, void* unused, GeometryRefreshItem** aHandle)
{
    NiPoint3 viewPoint(*reinterpret_cast<NiPoint3*>(capture->pCamera + 0xA0));
    BGSTerrainChunk* pchunk = (*aHandle)->Data;
    if (pchunk) {
        char* first = pchunk->spNode;
        char* second = pchunk->spWaterNode;
        if (BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(pchunk->pNode)) {
            if (first) {
                GeometryRefreshSetState(first, 0);
                ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(BSShaderManager_St, first, &viewPoint, capture->kCullProc);
            }
            if (second) {
                GeometryRefreshSetState(second, 0);
                ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(BSShaderManager_St, second, &viewPoint, capture->kCullProc);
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
    return BSContainer::Continue;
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

struct BGSTerrainChunk
{
    void BGSTerrainChunk_dtor();
    BGSTerrainChunk* BGSTerrainChunk_scalar_deleting_dtor(uint32_t flags);
};

BGSTerrainChunk* BGSTerrainChunk::BGSTerrainChunk_scalar_deleting_dtor(uint32_t flags)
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
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSBtrDB {
// Releases a tracked allocation after tearing down its two owned references.
// BSFixedString_dtor releases the tracked form at offset 0x20; BGSBtrDB_DBTraits_ArgsType_dtor drops
// the two remaining references held by the object.  // Original: BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs::scalar deleting destru.... src: reasoned name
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSBtrDB

// @f4 0x1407bd4c0  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_BGSTerrainChunk {
struct Resource;
struct Owner;
struct Request;
struct ResourceHandle { Resource* pEntry; };

struct BSResource_StreamerTraits_StreamRequest
{
    uint64_t KeyHigh;
    uint64_t KeyLow;
    void* pLeft;
    void* pRight;
    ResourceHandle ppRoot;
    ResourceHandle ParentAndBlack;
    BSFixedString ppTableSlot;
    Request* pEntry;
};

struct BSResource_EntryDBTraits_CArgs
{
    uint64_t UserArgs_pNode;
    uint32_t UserArgs_iCellX;
    uint32_t UserArgs_iCellY;
    ResourceHandle UserArgs_Diffuse;
    ResourceHandle UserArgs_Normal;
    BSFixedString NameText;
};

struct RequestPool
{
    const BSResource_StreamerTraits_StreamRequest* Slots() const
    {
        const size_t slotOffset = 0x2000;
        return reinterpret_cast<const BSResource_StreamerTraits_StreamRequest*>(reinterpret_cast<const char*>(this) + slotOffset);
    }

    BSResource_EntryDBTraits_CArgs* Details()
    {
        const size_t detailOffset = 0xe400;
        return reinterpret_cast<BSResource_EntryDBTraits_CArgs*>(reinterpret_cast<char*>(this) + detailOffset);
    }
};
ResourceHandle& BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(ResourceHandle& destination, ResourceHandle& source);
BSFixedString& BSFixedString_operator_assign(BSFixedString& destination, const BSFixedString& source);

Request* BSResource_Streamer_AcquireEntry_BGSTerrainChunk(RequestPool* pool, BSResource_StreamerTraits_StreamRequest* apReq, BSResource_EntryDBTraits_CArgs* arArgs)
{
    Request* presult = apReq->pEntry;
    const uint32_t index = static_cast<uint32_t>(apReq - pool->Slots());
    BSResource_EntryDBTraits_CArgs& record = pool->Details()[index];
    arArgs->UserArgs_pNode = record.UserArgs_pNode;
    arArgs->UserArgs_iCellX = record.UserArgs_iCellX;
    arArgs->UserArgs_iCellY = record.UserArgs_iCellY;
    BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(arArgs->UserArgs_Diffuse, record.UserArgs_Diffuse);
    BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(arArgs->UserArgs_Normal, record.UserArgs_Normal);
    BSFixedString_operator_assign(arArgs->NameText, record.NameText);
    apReq->pEntry = 0;
    return presult;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSTerrainChunk

// @f4 0x1407bd560  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void AcquireReadCtrl() {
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
    AcquireReadCtrl();
    BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk(this, arID);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk

// @f4 0x1407bd610  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk {
struct ID
{
    uint32_t uiFile;    // 00
    uint32_t uiExt;    // 04
    uint32_t uiDir; // 08

    uint64_t Wide() const { return ((uint64_t)uiExt << 32) | uiFile; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (uiDir == a_rhs.uiDir); }
};

struct Entry
{
    ID NameID;                // 00
    volatile long Ctrl; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_BGSTerrainChunk;

Entry** BSResource_REntryCache_Search_BGSTerrainChunk(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSTerrainChunk(a_map, arID, &BSResource_REntryCache_deadbeef_BGSTerrainChunk);
    if (slot) {
        Entry* pentry = *slot;
        if (pentry && pentry != &BSResource_REntryCache_deadbeef_BGSTerrainChunk && pentry->NameID == *arID) {
            _InterlockedIncrement(&pentry->Ctrl);
            _mm_mfence();
            result = pentry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk

// @f4 0x1407bd690  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSTerrainChunk {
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

void BSResource_REntryCache_AcquireReadCtrl_BGSTerrainChunk(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	unsigned int oldCount = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(oldCount, oldCount + 1)) != oldCount)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			oldCount = apCtrl->iValue;
		}
		else
			oldCount = iOld;
		oldCount &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSTerrainChunk

// @f4 0x1407bd720  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainChunk {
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

void BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainChunk(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainChunk

// @f4 0x1407bd7a0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BGSTerrainChunk {
void** BSTObjectArena_Reserve_BGSTerrainChunk(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BGSTerrainChunk(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_BGSTerrainChunk(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSTerrainChunk

// @f4 0x1407bd7d0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk {
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[0x400];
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk(void* apElement) {
    unsigned int i;
    for (i = uiQueueAlloced; ; i = uiQueueAlloced) {
        if (((uiQueueFetched ^ (i + 1)) & 0x3ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&uiQueueAlloced, i + 1, i) == i) {
            break;
        }
    }
    QueueA[i & 0x3ff] = apElement;
    unsigned int j = uiQueueEnd;
    if (QueueA[j & 0x3ff]) {
        do {
            if (uiQueueEnd == uiQueueAlloced) {
                break;
            }
            if (_InterlockedCompareExchange(&uiQueueEnd, j + 1, j) != j) {
                break;
            }
            j = uiQueueEnd;
        } while (QueueA[j & 0x3ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk

// @f4 0x1407bd8f0  bscore/BSTObjectArena.h:554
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
Cursor* BSTObjectArena_Begin_BGSTerrainChunk(Container* container, Cursor* result)
{
    *result = container->pCurrHeadPos == container->pCurrAddPos ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1407bd960  bsresource/BSResourceEntryDB.h:615
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSBtrDB {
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
void BSResource_EntryDBBase_CallFactoryCreate_BGSBtrDB(Contextbd960 a_context, void* arspCurr, void* apNameText, void* arUserArgs, Recordbd960* apEntry)
{
	BGSBtrDB_DBTraits_Create(arspCurr, apNameText, arUserArgs, &apEntry->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSBtrDB

// @f4 0x1407bd9a0  bsresource/BSResourceEntryDB.h:635
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSBtrDB {
void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler
{
	void BSResource_EntryDBBase_CallWaitForEntry_BGSBtrDB(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler::BSResource_EntryDBBase_CallWaitForEntry_BGSBtrDB(void* apEntry, bool abFlush, unsigned int auiMaxPriority, Extra arEntryDB)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSBtrDB

// @f4 0x1407bd9d0  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BGSBtrDB {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSTerrainChunk(this, apEntry);
    }
};

struct BSResource_EntryBucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[9920];
    BSResource_EntryBucketQueue ReleaseQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1407bd9d0
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == BSResource::EntryDBBaseUtil_TryFailAction::TFA_RELEASE) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BGSBtrDB

// @f4 0x1407bda20  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BGSBtrDB(void*);

void BSResource_EntryDB_BGSBtrDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BGSBtrDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_CancelLoads

// @f4 0x1407bda30  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BGSTerrainChunk {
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
void BSTObjectArena_Clear_BGSTerrainChunk(BSTObjectArena* arena, bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_Clear_BGSTerrainChunk

// @f4 0x1407bdb80  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct BSTLocklessQueue_PtrMultiProdCons {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk();

    uint64_t       QueueA[0x400];  // 0
    Bucket buckets[4];    // 2000
};

void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk()
{
    memset(QueueA, 0, sizeof(QueueA));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk

// @f4 0x1407bdbc0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_BGSTerrainChunk {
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

void BSResource_REntryCache_Clear_BGSTerrainChunk(BSResource_REntryCache* apThis)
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
}   // namespace ns_BSResource_REntryCache_Clear_BGSTerrainChunk

// @f4 0x1407bdc80  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BGSTerrainChunk {
// BSTObjectArena_ClearFront_BGSTerrainChunk: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct BSTObjectArena
{
    void BSTObjectArena_ClearFront_BGSTerrainChunk(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* pHead;
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* pool, SlotBlock* block);

void BSTObjectArena::BSTObjectArena_ClearFront_BGSTerrainChunk(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->slots + 128)
    {
        SlotBlock* next = pHead->next;
        if (pHead == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        }
        else
        {
            pHead->next = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSTerrainChunk

// @f4 0x1407bdea0  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_BGSTerrainChunk {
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
BSResource_Entry* BSResource_REntryCache_Create_BGSTerrainChunk(void* owner, void* arID)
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
}   // namespace ns_BSResource_REntryCache_Create_BGSTerrainChunk

// @f4 0x1407bdf20  bsresource/BSResourceEntryDB.h:1624
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_Demand {
extern "C" void* BSResource_ID_ctor_char_BSResourceID(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member(void* a0, void* apNameText, void* arResult, unsigned char abCreateIfNotExist, void* aArgs)
{
    void* resolved[2];
    return BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(static_cast<char*>(a0) + 0x100, apNameText,
                 BSResource_ID_ctor_char_BSResourceID(&resolved[0]), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_Demand

// @f4 0x1407bdf90  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk {
struct Entry;
struct BSResource_ID;

void BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk(Entry* entry);

// The per-thread context a lookup holds while it may create an entry.
struct ThreadContext {
    bool BSResource_SDirectory2_Exists(const BSResource_ID* key);
    void BSResource_SDirectory2_HandlePolicy_ReleaseReader();
};

// Holds the calling thread's context for the duration of a lookup.
struct BSTSmartPointer {
    BSTSmartPointer* BSResource_SDirectory2_GetReader();
    void Release() { pPtr->BSResource_SDirectory2_HandlePolicy_ReleaseReader(); }

    ThreadContext* pPtr;
};

// Creates a missing entry inside the scope of a held thread context.
struct CreateEntryFunctor {
    BSTSmartPointer* hr;
};

// The keyed entry table.
struct EntryTable {
    Entry* BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB(const BSResource_ID* key, void (*created)(Entry*));
    Entry* BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(const BSResource_ID* key);
    Entry* BSResource_REntryCache_Acquire_lambda_2694c30d(const BSResource_ID* key, const CreateEntryFunctor& create);
};

// A counted reference to an entry.
struct BSResource_RHandleType {
    BSResource_RHandleType& BSResource_RHandleType_operator_assign_BGSTerrainChunk(Entry* entry);

    Entry* pEntry;
};

struct EntryManager {
    uint32_t BSResource_EntryDBBase_DemandEntry_BGSBtrDB(const char* name, Entry* entry, BSResource_RHandleType& result, void* context, bool create);
    uint32_t BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(const char* name, const BSResource_ID* key, BSResource_RHandleType& result, bool create, void* context);

    uint8_t unk00[0x80];
    EntryTable table;
};

// Looks up (or creates) the entry for a key and hands it to the request.
uint32_t EntryManager::BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(const char* apNameText, const BSResource_ID* arNameID, BSResource_RHandleType& arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    Entry* entry;
    if (abCreateIfNotExist) {
        entry = table.BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB(arNameID, BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk);
    } else {
        entry = table.BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(arNameID);
        if (!entry) {
            BSTSmartPointer scope;
            scope.BSResource_SDirectory2_GetReader();
            if (scope.pPtr->BSResource_SDirectory2_Exists(arNameID)) {
                CreateEntryFunctor functor = { &scope };
                entry = table.BSResource_REntryCache_Acquire_lambda_2694c30d(arNameID, functor);
            }
            scope.Release();
        }
    }
    if (!entry)
        return BSResource::EC_NOT_EXIST;
    if (arResult.pEntry == entry)
        arResult.BSResource_RHandleType_operator_assign_BGSTerrainChunk(0);
    return BSResource_EntryDBBase_DemandEntry_BGSBtrDB(apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk

// @f4 0x1407be0a0  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BGSBtrDB_char_BGSTerrainChunk {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor_char_BSResourceID(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_BGSBtrDB_char_BGSTerrainChunk(void* target, void* apNameNext, void* arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand_BGSBtrDB_ID_BGSTerrainChunk(target, apNameNext, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BGSBtrDB_char_BGSTerrainChunk

// @f4 0x1407be100  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BGSBtrDB {
// Reference-counted object (count word at +0xc, release through slot 0).
struct Stream {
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
    virtual void DoStartTaggedPrioritizedRead();
    virtual void DoWaitTags();
    virtual void DoPrefetchAll();
    virtual bool DoGetName(BSFixedString* name);

    uint32_t uiTotalSize;
    uint32_t uiFlags;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, Stream** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BGSBtrDB_DBTraits_Create(Stream** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_BGSBtrDB(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    Stream* pcurr = nullptr;
    int eaction = 0;
    int eresult = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_BGSTerrainChunk(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->DoGetName(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        BGSBtrDB_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }
    Stream* owned = pcurr;
    if (owned) {
        uint32_t current = owned->uiFlags;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(&owned->uiFlags, desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return eresult;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BGSBtrDB

// @f4 0x1407be220  bsresource/BSResourceEntryDB.h:1371
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB(char*, int, unsigned char);
void BSResource_EntryDB_BGSBtrDB_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB(self + 0x100, aPriority, 1); }

// @f4 0x1407be230  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BGSTerrainChunk(void*);

void BSResource_EntryDB_BGSBtrDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BGSTerrainChunk(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x1407be350  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSBtrDB {
struct BSResource_EntryDBBase;
struct WorkItem;

struct WorkQueue
{
    long lockWord;
    WorkItem* head;
    WorkItem** tailLink;
};

struct WorkQueues
{
    WorkQueue Buckets[128];
    long uiStep;
};

struct QueueWorkVisitor
{
    BSResource_EntryDBBase* __this;
};

extern void BSResource_EntryBucketQueue_Process_lambda_ae42f537(WorkQueues* queues, QueueWorkVisitor& visitor);

struct BSResource_EntryDBBase
{
    unsigned char stateBeforeQueues[0x13600];
    WorkQueues ReleaseQueue;

    void BSResource_EntryDBBase_FlushReleaseQueue_BGSBtrDB();
};

void BSResource_EntryDBBase::BSResource_EntryDBBase_FlushReleaseQueue_BGSBtrDB()
{
    QueueWorkVisitor visitor = { this };
    BSResource_EntryBucketQueue_Process_lambda_ae42f537(&ReleaseQueue, visitor);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSBtrDB

// @f4 0x1407be370  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_ae42f537(void* target, void** pptr);

struct BSResource_EntryDBBase {
    uint8_t arr[0x13600];
    unsigned char ReleaseQueue[0xc08];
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
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_ae42f537(p->ReleaseQueue, &ptr);
        }
    } else {
        BSResource_EntryDBBase* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_ae42f537(p->ReleaseQueue, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_FlushReleases_bool

// @f4 0x1407be3f0  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_FlushReleases_BGSTerrainChunk {
// A visitor that carries one pointer.
struct Visitor {
    char* __this;
};

void BSResource_EntryBucketQueue_Process_lambda_ae42f537(char* container, Visitor* visitor);

// BSResource_EntryDB_BGSBtrDB_DBTraits_FlushReleases: visits the container at offset 0x13700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_BGSBtrDB_DBTraits_FlushReleases(char* self)
{
    Visitor visitor;
    visitor.__this = self + 0x100;
    BSResource_EntryBucketQueue_Process_lambda_ae42f537(visitor.__this + 0x13600, &visitor);
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_FlushReleases_BGSTerrainChunk

// @f4 0x1407be500  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BGSBtrDB {
struct BSTSmartPointer {
    void* pPtr;
};

struct BSResource_EntryDBBase {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk();
extern void* BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(BSTSmartPointer* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_2694c30d(char* table, void* key, BSTSmartPointer** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BGSBtrDB(BSResource_EntryDBBase* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* pentry;
    if (abCreateIfNotExist) {
        pentry = BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk);
    } else {
        pentry = BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(&owner->table, arNameID);
        if (!pentry) {
            BSTSmartPointer handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.pPtr, arNameID)) {
                BSTSmartPointer* createStream = &handle;
                pentry = BSResource_REntryCache_Acquire_lambda_2694c30d(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.pPtr);
        }
    }
    *output = pentry;
    return pentry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BGSBtrDB

// @f4 0x1407be5f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSBtrDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtrDB;
Singleton* BSResource_EntryDB_BGSBtrDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSBtrDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSBtrDB)
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB = BSResource_EntryDB_BGSBtrDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtrDB);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSBtrDB

// @f4 0x1407be620  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSBtrDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtrDB;
Singleton* BSResource_EntryDB_BGSBtrDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSBtrDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSBtrDB)
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB = BSResource_EntryDB_BGSBtrDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtrDB);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSBtrDB

// @f4 0x1407be650  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_BGSTerrainChunk {
class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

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
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSTerrainChunk*,
            BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBtrDB::DBTraits> >,
    512> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1407be650
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool bfound = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            bfound = true;
        }
    } while (pcurrent && !bfound);

    if (!bfound) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* pgrandparent = Traits::RBTNodeAccess::GetParent(par);
                bool bdone = (par == pgrandparent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, pgrandparent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, pgrandparent);
                if (bdone) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BGSTerrainChunk

// @f4 0x1407be860  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSBtrDB {
// BSResource::EntryDB<BGSBtrDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtrDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtrDB_DBTraits();
};

extern BSResource_EntryDBBGSBtrDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBtrDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtrDB_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global) {
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global->~BSResource_EntryDBBGSBtrDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSBtrDB

// @f4 0x1407be890  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSBtrDB {
// BSResource::EntryDB<BGSBtrDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtrDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtrDB_DBTraits();
};

extern BSResource_EntryDBBGSBtrDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtrDB::DBTraits>>>>
struct BSResource_EntryDBBGSBtrDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtrDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global) {
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global->~BSResource_EntryDBBGSBtrDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BGSBtrDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSBtrDB

// @f4 0x1407bea60  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk {
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[0x400];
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

    void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk() {
    for (;;) {
        unsigned int i = uiQueueStart;
        if (i == uiQueueEnd) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&uiQueueStart, i + 1, i) == i) {
            void* pelement = QueueA[i & 0x3ff];
            QueueA[i & 0x3ff] = nullptr;
            unsigned int j = uiQueueFetched;
            if (!QueueA[uiQueueFetched & 0x3ff]) {
                do {
                    if (uiQueueFetched == uiQueueStart) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&uiQueueFetched, j + 1, j) != j) {
                        break;
                    }
                    j = uiQueueFetched;
                } while (!QueueA[uiQueueFetched & 0x3ff]);
            }
            return pelement;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk

// @f4 0x1407beb20  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk() {}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk

// @f4 0x1407beb30  bsresource/BSResourceEntryDB.h:845
namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BGSBtrDB {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BGSBtrDB(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry_BGSBtrDB(void* self, void* apEntry, uint8_t abFlush, uint32_t auiMaxPriority, void* arEntryDB)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB)) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSBtrDB(self, apEntry, arEntryDB);
    }
}
}   // namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BGSBtrDB

// @f4 0x1407beba0  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_BGSTerrainChunk {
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
bool BSResource_EntryQueue_Pop_BGSTerrainChunk(BSResource_EntryQueue* queue, BSResource_Entry** arpEntry)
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
}   // namespace ns_BSResource_EntryQueue_Pop_BGSTerrainChunk

// @f4 0x1407bedd0  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB {
struct BSFixedString;
void BSFixedString_ctor(BSFixedString* string) throw();
void BSFixedString_dtor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString() throw() { BSFixedString_ctor(this); }
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    void* pData;
};

struct BGSBtrDB_DBTraits_ArgsType;
void BGSBtrDB_DBTraits_ArgsType_dtor(BGSBtrDB_DBTraits_ArgsType* cursor) throw();

// The position part of a search, released by BGSBtrDB_DBTraits_ArgsType_dtor.
struct BGSBtrDB_DBTraits_ArgsType {
    BGSBtrDB_DBTraits_ArgsType() throw() : pNode(0), unk08(0), Diffuse(0), Normal(0) {}
    ~BGSBtrDB_DBTraits_ArgsType() throw() { BGSBtrDB_DBTraits_ArgsType_dtor(this); }

    void* pNode;
    void* unk08;
    void* Diffuse;
    void* Normal;
};

// Where a search through the entries has got to.
struct SearchState {
    BGSBtrDB_DBTraits_ArgsType UserArgs;
    BSFixedString NameText;
};

struct Entry;

struct EntryMap {
    Entry* BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainChunk(uint32_t id, SearchState* state) throw();
};

struct Owner {
    bool BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB(uint32_t id, bool flag);
    bool BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtrDB(Entry* entry, SearchState* state, bool flag) throw();

    uint64_t pRootLocation;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t ECache_ppTable;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    EntryMap entries;
};

// Goes through the entries with the given id until one of them is accepted. Returns whether there was any entry
// with that id.
bool Owner::BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB(uint32_t aPriority, bool abSkipIfBusy)
{
    SearchState cargs;
    Entry* pentry = entries.BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainChunk(aPriority, &cargs);
    bool bresult = pentry != 0;
    if (bresult && !BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtrDB(pentry, &cargs, abSkipIfBusy)) {
        for (pentry = entries.BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainChunk(aPriority, &cargs); pentry; pentry = entries.BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainChunk(aPriority, &cargs)) {
            if (BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtrDB(pentry, &cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return bresult;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB

// @f4 0x1407beed0  bsresource/bsresourcestreamer.h:653
namespace ns_BSResource_Streamer_PopMatchingEntry_BGSTerrainChunk {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct StreamRequest {
    uint64_t KeyHigh;
    uint8_t pad08[0x10];
    StreamRequest* pRight; // here a list link: next dead
    uint8_t pad20[0x10];
    StreamRequest** ppTableSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSTerrainChunk(void* streamer, const BSResource::Entry* entry);
BSResource::Entry* __fastcall BSResource_Streamer_AcquireEntry_BGSTerrainChunk(void* streamer, BSResource::StreamRequest* req, BSResource::CArgs* dst);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BGSTerrainChunk(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x13400];
    LightLock SchedProtect;
    uint8_t padLock[0x8c];
    StreamRequest* pLowest;
    StreamRequest* volatile pTombstone;
    uint32_t TableActive;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1407beed0
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgsResult) {
    Entry* pentry = 0;
    StreamRequest* pdead = 0;
    BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(this, &pdead);
    {
        AutoLightLock guard(SchedProtect);
        StreamRequest* preq = BSResource_Streamer_TableFind_BGSTerrainChunk(this, apEntry);
        if (preq) {
            pentry = BSResource_Streamer_AcquireEntry_BGSTerrainChunk(this, preq, &arArgsResult);
            if (preq == pLowest) {
                pLowest = BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(preq);
            }
            BSTIntrusiveRBTree_Remove_BGSTerrainChunk(preq);
            StreamRequest** ppSlot = preq->ppTableSlot;
            *ppSlot = pTombstone;
            StreamRequest* pOld = pdead;
            preq->ppTableSlot = 0;
            --TableActive;
            pdead = preq;
            preq->pRight = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(this, pdead);
    return pentry;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BGSTerrainChunk

// @f4 0x1407bf1b0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk {
// The data a node refers to; the class is not identified yet.
struct BSResource_Entry {
    uint64_t unk00;
    uint32_t NameID_uiDir;
    uint32_t Ctrl;
};

// A node of a tree whose parent link keeps a flag in its low bit; the class is not identified yet.
struct BSResource_StreamerTraits_StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    BSResource_StreamerTraits_StreamRequest* pLeft;
    BSResource_StreamerTraits_StreamRequest* pRight;
    uint64_t ppRoot;
    uintptr_t ParentAndBlack;
    void** ppTableSlot;
    BSResource_Entry* pEntry;

    BSResource_StreamerTraits_StreamRequest* GetParent() const { return reinterpret_cast<BSResource_StreamerTraits_StreamRequest*>(ParentAndBlack & ~static_cast<uintptr_t>(1)); }

    bool InUse() const
    {
        if (pEntry) {
            switch (pEntry->Ctrl & 0x70000000) {
            case 0x30000000:
            case 0x40000000:
            case 0x50000000:
                break;
            default:
                return true;
            }
        }
        return false;
    }

    BSResource_StreamerTraits_StreamRequest* GetNext() const
    {
        const BSResource_StreamerTraits_StreamRequest* child = this;
        BSResource_StreamerTraits_StreamRequest* next = nullptr;
        if (pRight) {
            next = pRight;
            while (next->pLeft) {
                next = next->pLeft;
            }
        } else {
            BSResource_StreamerTraits_StreamRequest* parent = GetParent();
            while (parent) {
                if (next) {
                    break;
                }
                if (parent->pLeft == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        return next;
    }
};

void BSTIntrusiveRBTree_Remove_BGSTerrainChunk(BSResource_StreamerTraits_StreamRequest* node);

// 0x100 bytes of fields not identified yet.
struct Unknown_Block100 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
};

// 0x1000 bytes of fields not identified yet.
struct Unknown_Block1000 {
    Unknown_Block100 unk000;
    Unknown_Block100 unk100;
    Unknown_Block100 unk200;
    Unknown_Block100 unk300;
    Unknown_Block100 unk400;
    Unknown_Block100 unk500;
    Unknown_Block100 unk600;
    Unknown_Block100 unk700;
    Unknown_Block100 unk800;
    Unknown_Block100 unk900;
    Unknown_Block100 unka00;
    Unknown_Block100 unkb00;
    Unknown_Block100 unkc00;
    Unknown_Block100 unkd00;
    Unknown_Block100 unke00;
    Unknown_Block100 unkf00;
};

// The owner of the tree; the class is not identified yet.
class BSResource_Streamer {
public:
    BSResource_StreamerTraits_StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk(BSResource_StreamerTraits_StreamRequest** freeList);

    Unknown_Block1000 unk00000;
    Unknown_Block1000 unk01000;
    Unknown_Block1000 unk02000;
    Unknown_Block1000 unk03000;
    Unknown_Block1000 unk04000;
    Unknown_Block1000 unk05000;
    Unknown_Block1000 unk06000;
    Unknown_Block1000 unk07000;
    Unknown_Block1000 unk08000;
    Unknown_Block1000 unk09000;
    Unknown_Block1000 unk0a000;
    Unknown_Block1000 unk0b000;
    Unknown_Block1000 unk0c000;
    Unknown_Block1000 unk0d000;
    Unknown_Block1000 unk0e000;
    Unknown_Block1000 unk0f000;
    Unknown_Block1000 unk10000;
    Unknown_Block1000 unk11000;
    Unknown_Block1000 unk12000;
    Unknown_Block100 unk13000;
    Unknown_Block100 unk13100;
    Unknown_Block100 unk13200;
    Unknown_Block100 unk13300;
    uint64_t unk13400;
    uint64_t unk13408;
    uint64_t unk13410;
    uint64_t unk13418;
    uint64_t unk13420;
    uint64_t unk13428;
    uint64_t unk13430;
    uint64_t unk13438;
    uint64_t RescheduleSearchRequest_KeyHigh;
    uint64_t RescheduleSearchRequest_KeyLow;
    uint64_t RescheduleSearchRequest_pLeft;
    uint64_t RescheduleSearchRequest_pRight;
    uint64_t RescheduleSearchRequest_ppRoot;
    uint64_t RescheduleSearchRequest_ParentAndBlack;
    uint64_t RescheduleSearchRequest_ppTableSlot;
    uint64_t RescheduleSearchRequest_pEntry;
    uint64_t unk13480;
    uint64_t pRoot;
    BSResource_StreamerTraits_StreamRequest* pLowest;
    void* pTombstone;
    uint32_t TableActive;
};

// Releases nodes from the front of the tree until one whose data is still in use; returns that node.
BSResource_StreamerTraits_StreamRequest* BSResource_Streamer::BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk(BSResource_StreamerTraits_StreamRequest** appDeadHead)
{
    BSResource_StreamerTraits_StreamRequest* preq = pLowest;
    if (preq) {
        do {
            if (preq->InUse()) {
                break;
            }
            BSResource_StreamerTraits_StreamRequest* next = preq->GetNext();
            if (preq == pLowest) {
                pLowest = next;
            }
            BSTIntrusiveRBTree_Remove_BGSTerrainChunk(preq);
            *preq->ppTableSlot = pTombstone;
            preq->ppTableSlot = nullptr;
            --TableActive;
            preq->pRight = *appDeadHead;
            *appDeadHead = preq;
            preq = next;
        } while (preq);
    }
    return preq;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk

// @f4 0x1407bf530  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSBtrDB {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct BSFixedString {
    const char* pData;
};

struct MovePtr {
    void* p;
    MovePtr() {}
    MovePtr(MovePtr& o) : p(o.p) { o.p = 0; }
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    uint32_t fC;
    MovePtr p10;
    MovePtr p18;
    BSFixedString str;
    CArgs(CArgs& o)
        : f0(o.f0), f8(o.f8), fC(o.fC), p10(o.p10), p18(o.p18)
    {
    }
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_2(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_BGSTerrainChunk(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtrDB(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
void BGSBtrDB_DBTraits_ArgsType_dtor(BSResource::CArgs* args);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407bf530
uint32_t EntryDBBase::QueueToStreamer(const char* apNameText, Entry* apEntry, uint32_t aPriority, CArgs& arUserArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apNameText);

    CArgs cargs(arUserArgs);
    BSFixedString_ctor_2(&cargs.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t popPriority = aPriority ? (aPriority - 1) : 0;
    uint32_t eresult = 6;
    while (!BSResource_Streamer_Request_BGSTerrainChunk(kStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtrDB(this, popPriority, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtrDB(this, apEntry, &cargs, 0);
            eresult = ((apEntry->Ctrl & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&cargs.str);
    BGSBtrDB_DBTraits_ArgsType_dtor(&cargs);
    return eresult;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSBtrDB

// @f4 0x1407bf670  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BGSBtrDB {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, ...> >::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       Buckets[128];         // +0x0000
    unsigned int uiStep;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x13600];
    EntryBucketQueue ReleaseQueue;      // +0x13600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.uiStep + 127;

    Bucket *bucket = &queue.Buckets[a[0] & 127];
    BSResource_EntryQueue_Push_BGSTerrainChunk(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_BGSBtrDB

// @f4 0x1407bf6e0  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_BGSTerrainChunk {
struct Entry; // src: PDB 1.10.155

struct EntryQueue { // src: PDB 1.10.155
    BSSpinLock Lock;
    unsigned int uiPad08;
    unsigned int uiPad0C;
    Entry* ppTail;
};

struct ReleaseQueue { // src: PDB 1.10.155
    EntryQueue Buckets[128];
    volatile unsigned int uiStep;
};

struct EntryDB { // src: PDB 1.10.155
    char pad[0x13700];
    ReleaseQueue ReleaseQueue;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

extern "C" char BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry* apEntry); // src: PDB 1.10.155 (ReleaseEntryAction)
extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(EntryQueue* apBucket, Entry* apEntry); // src: PDB 1.10.155 (Push)

void BSResource_RHandleType_Release_BGSTerrainChunk(Entry* apEntry) // src: PDB 1.10.155 (RHandleType::Release)
{
    if (apEntry != nullptr)
    {
        EntryDB* pEntryDB = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            unsigned int uiIndex = pEntryDB->ReleaseQueue.uiStep + 127;
            uiIndex &= 0x7F;
            BSResource_EntryQueue_Push_BGSTerrainChunk(&pEntryDB->ReleaseQueue.Buckets[uiIndex], apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BGSTerrainChunk

// @f4 0x1407bf750  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_BGSTerrainChunk {

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BGSBtrDB {
    struct DBTraits {
        struct ArgsType {
            ~ArgsType();
            uint64_t unk00, unk08, unk10, unk18;
        };
    };
}

namespace BSResource {
    struct EntryBase {};

    template <class T>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class Data, class Args>
    class Entry : public EntryBase {};

    template <class EntryT>
    class EntryQueue {
    public:
        uint64_t unk00, unk08, unk10;
        void Push(EntryT* apEntry);
    };

    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> MyEntry;

    template <>
    class EntryDB<BGSBtrDB::DBTraits> {
    public:
        uint64_t pad00[0x13700 / 8];
        EntryQueue<MyEntry> buckets[128];
        uint32_t uiWriteBucket;
    };

    template <class EntryT, class DB>
    class RHandleType;
}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

namespace BSResource {
    template <class EntryT, class DB>
    class RHandleType {
    public:
        EntryT* pEntry;
        void Release() {
            if (pEntry) {
                DB* db = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
                if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                    uint32_t idx = db->uiWriteBucket + 0x7fu;
                    const uint32_t* pIdx = &idx;
                    db->buckets[*pIdx & 0x7fu].Push(pEntry);
                }
            }
        }
    };

    template <class HandleT, unsigned int COUNT>
    struct StreamerTraits {
        struct StreamRequest {
            uint64_t pad00[0x38 / 8];
            HandleT pEntry;
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int SIZE, unsigned int ALIGN>
    class PtrMultiProdCons {
    public:
        void Add(T* apItem);
    };
}

namespace BSResource {
    struct SlotInfo {
        BGSBtrDB::DBTraits::ArgsType kArgs;
        BSFixedString kName;
    };

    template <class HandleT, unsigned int COUNT>
    class Streamer {
    public:
        uint64_t pad00[0x2000 / 8];
        typename StreamerTraits<HandleT, COUNT>::StreamRequest kRequests[648];
        BSTLocklessQueue::PtrMultiProdCons<typename StreamerTraits<HandleT, COUNT>::StreamRequest, 1024, 0> kFreeRequests;
        uint8_t padC208[0x21F8];
        SlotInfo kInfos[648];

    private:
        void ReleaseRequest(typename StreamerTraits<HandleT, COUNT>::StreamRequest* apReq);
    };
}

typedef BSResource::RHandleType<BSResource::MyEntry, BSResource::EntryDB<BGSBtrDB::DBTraits> > MyHandle;

// src: PC_PDB_2019 0x1407bf750
template <>
void BSResource::Streamer<MyHandle, 512>::ReleaseRequest(BSResource::StreamerTraits<MyHandle, 512>::StreamRequest* apReq) {
    MyHandle kHandle = apReq->pEntry;
    apReq->pEntry.pEntry = 0;
    uint32_t uiIndex = static_cast<uint32_t>(apReq - kRequests);
    SlotInfo& rInfo = kInfos[uiIndex];
    rInfo.kName.~BSFixedString();
    rInfo.kArgs.~ArgsType();
    kFreeRequests.Add(apReq);
    kHandle.Release();
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BGSTerrainChunk

// @f4 0x1407bf920  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_BGSTerrainChunk {
struct BSResource_StreamerTraits_StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    BSResource_StreamerTraits_StreamRequest* pLeft;
    BSResource_StreamerTraits_StreamRequest* pRight;
    BSResource_StreamerTraits_StreamRequest** ppRoot;
    uintptr_t ParentAndBlack;

    BSResource_StreamerTraits_StreamRequest* GetParent() const {
        return reinterpret_cast<BSResource_StreamerTraits_StreamRequest*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSResource_StreamerTraits_StreamRequest* p) {
        ParentAndBlack &= static_cast<uintptr_t>(1);
        ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            ParentAndBlack |= 1;
        } else {
            ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        ParentAndBlack = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_LeftRight(BSResource_StreamerTraits_StreamRequest** rootPtr, BSResource_StreamerTraits_StreamRequest*& x, BSResource_StreamerTraits_StreamRequest*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_RightLeft(BSResource_StreamerTraits_StreamRequest** rootPtr, BSResource_StreamerTraits_StreamRequest*& x, BSResource_StreamerTraits_StreamRequest*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(BSResource_StreamerTraits_StreamRequest* node) {
    bool isBlack = node->IsBlack();
    BSResource_StreamerTraits_StreamRequest** rootPtr = node->ppRoot;
    BSResource_StreamerTraits_StreamRequest* x;
    BSResource_StreamerTraits_StreamRequest* pparent;
    BSResource_StreamerTraits_StreamRequest* y = node;
    BSResource_StreamerTraits_StreamRequest* cx;
    BSResource_StreamerTraits_StreamRequest* cp;

    BSResource_StreamerTraits_StreamRequest* pleftChild = node->pLeft;
    BSResource_StreamerTraits_StreamRequest* right = 0;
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
        BSResource_StreamerTraits_StreamRequest* nodeParent = node->GetParent();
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
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSTerrainChunk_BGSBtrDB_512_RightLeft(rootPtr, x, pparent);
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
}   // namespace ns_BSTIntrusiveRBTree_Remove_BGSTerrainChunk

// @f4 0x1407bfac0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BGSTerrainChunk {
// One 1 KB block of the list; the link follows the payload.
struct ListBlock
{
    uint8_t payload[0x400];
    ListBlock* next;  // 0x400
};

// Singly linked list of blocks with a free list for reuse.
struct BSTObjectArena
{
    void* pScrapHeap;
    ListBlock* pHead;        // 0x08
    ListBlock** ppTail;   // 0x10
    ListBlock* pCurr;        // 0x18
    ListBlock* pAvail;  // 0x20
    ListBlock* pCurrAddPos;   // 0x28
    ListBlock* pCurrHeadPos;  // 0x30
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* list, ListBlock* block);

// Removes the first block; it is either released or kept on the free list.
void BSTObjectArena_RemoveHeadPage_BGSTerrainChunk(BSTObjectArena* list, bool abFreeMemory)
{
    ListBlock* block = list->pHead;
    ListBlock* next = block->next;
    if (block == list->pCurr)
    {
        list->ppTail = &list->pHead;
        list->pCurrAddPos = 0;
        list->pCurrHeadPos = 0;
        list->pCurr = 0;
    }
    else
    {
        list->pCurrHeadPos = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    }
    else
    {
        block->next = list->pAvail;
        list->pAvail = list->pHead;
    }
    list->pHead = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSTerrainChunk

// @f4 0x1407bfb40  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_BGSTerrainChunk {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BGSTerrainChunk(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_BGSTerrainChunk;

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
        BSTObjectArena_dtor_BGSTerrainChunk(this);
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
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BGSTerrainChunk) {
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
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BGSTerrainChunk

// @f4 0x1407bfe10  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_Request {
// BSResource_EntryDB_BGSBtrDB_DBTraits_Request: forwards a request to BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk on the owner's member, adding a value that BSResource_ID_ctor_char_BSResourceID builds in
// a local buffer; when the answer is 6, also calls the function the global BSResource_IEntryDB_QRequestQueuedCB_instance points to. Returns the answer.
// The owner, its member and the buffer are private stand-ins in own words.

struct Buffer
{
    uint8_t unknown000[0x10];
};

class Value;

struct Member
{
    uint8_t unknown000[0x8];
};

struct Owner
{
    uint8_t unknown000[0x100];
    Member member;
};

Value* BSResource_ID_ctor_char_BSResourceID(Buffer* buffer);
uint32_t BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

uint32_t BSResource_EntryDB_BGSBtrDB_DBTraits_Request(Owner* owner, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, void* aArgs)
{
    Buffer buffer;
    uint32_t result = BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk(&owner->member, apNameText, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_Request

// @f4 0x1407bfea0  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_2694c30d(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BGSTerrainChunk(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BGSBtrDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk(Container* container, void* apNameText, void* arNameID, layout::BSResource_RHandleType_Entry_BGSTerrainChunk* arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_BGSTerrainChunk_BGSBtrDB(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_2694c30d(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return BSResource::EC_NOT_EXIST;
    if (arResult->pEntry == item)
        BSResource_RHandleType_operator_assign_BGSTerrainChunk(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BGSBtrDB(container, apNameText, item, reinterpret_cast<void**>(arResult), aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk

// @f4 0x1407bffa0  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BGSBtrDB_char_BGSTerrainChunk {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_BGSBtrDB_char_BGSTerrainChunk(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, uint64_t arUserArgs)
{
    Local local;
    BSResource_EntryDBBase_Request_BGSBtrDB_ID_BGSTerrainChunk(object, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSBtrDB_char_BGSTerrainChunk

// @f4 0x1407c0140  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_BGSBtrDB {
struct ResourceStream;
struct StreamBinding;
struct StreamRegistration;

enum StreamOpenStatus
{
    NoDeferredRegistration,
    OpenedSeparately
};

struct StreamRegistry
{
    int32_t BSResource_EntryDBBase_RequestEntry_BGSBtrDB(const char* path, ResourceStream* stream,
        StreamBinding* binding, uint32_t priority, StreamRegistration& registration);
};

int32_t BSResource_EntryDBBaseUtil_RequestEntryAction(StreamRegistry* registry, ResourceStream* stream,
    StreamOpenStatus& openStatus, uint32_t priority);
StreamBinding* BSResource_RHandleType_operator_assign_BGSTerrainChunk(StreamBinding* binding, ResourceStream* stream);
int32_t BSResource_EntryDBBase_QueueToStreamer_BGSBtrDB(StreamRegistry* registry, const char* path,
    ResourceStream* stream, uint32_t priority, StreamRegistration& registration);

int32_t StreamRegistry::BSResource_EntryDBBase_RequestEntry_BGSBtrDB(const char* apNameText, ResourceStream* apEntry,
    StreamBinding* arResult, uint32_t aPriority, StreamRegistration& arUserArgs)
{
    StreamOpenStatus eaction = NoDeferredRegistration;
    const int32_t result = BSResource_EntryDBBaseUtil_RequestEntryAction(this, apEntry, eaction, aPriority);
    BSResource_RHandleType_operator_assign_BGSTerrainChunk(arResult, apEntry);
    if (eaction == OpenedSeparately)
        return BSResource_EntryDBBase_QueueToStreamer_BGSBtrDB(this, apNameText, apEntry, aPriority, arUserArgs);
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BGSBtrDB

// @f4 0x1407c01d0  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_BGSTerrainChunk {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BtrStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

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
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk;
extern StreamRequest* BSTIntrusiveRBTree_Search_BGSTerrainChunk(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BGSTerrainChunk(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BGSTerrainChunk(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* pTableA[TableCapacity];
    StreamRequest Queue_ObjectA[RequestCapacity];
    IncomingQueue Queue_Queued, Queue_Free;
    unsigned char CArgsA[RequestCapacity][40];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BGSTerrainChunk(&pRoot, item, &result);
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

// src: RTTI and modding community. The BGSBtrDB entry database forwards its load-priority merge to
// this streamer.
void BSResource_Streamer_Reschedule_BGSTerrainChunk(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->SchedProtect);
        queue->RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BGSTerrainChunk(queue->pRoot, &queue->RescheduleSearchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->pLowest) {
                queue->pLowest = next;
            }
            BSTIntrusiveRBTree_Remove_BGSTerrainChunk(item);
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
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk(&queue->Queue_Queued)) {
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
    BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(queue, &discard.head);
}

} // namespace BtrStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BGSTerrainChunk

// @f4 0x1407c05c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BGSTerrainChunk {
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

void** BSTObjectArena_Reserve_BGSTerrainChunk(BSTObjectArena* queue)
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
}   // namespace ns_BSTObjectArena_Reserve_BGSTerrainChunk

// @f4 0x1407c0650  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_BGSTerrainChunk {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BGSTerrainChunk(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x13488];
    StreamRequest* pRoot;
    StreamRequest* pLowest;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BGSTerrainChunk(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BGSTerrainChunk(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pLowest))
        pLowest = apReq;
    BSTIntrusiveRBTree_Insert_BGSTerrainChunk(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BGSTerrainChunk

// @f4 0x1407c06e0  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_BGSTerrainChunk {
// addr: 0x1407c06e0
// src: PC_PDB_2019 0x1407c06e0
// src: public symbol name, PC_PDB_2019 0x1407c06e0

struct StreamRequest
{
    uint64_t KeyHigh;
    uint64_t KeyLow;
    StreamRequest* pLeft;
    StreamRequest* pRight; // here a list link: next
};

extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk;

struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->KeyLow < arRHS.pReq->KeyLow) & (pReq->KeyHigh == arRHS.pReq->KeyHigh)) | (pReq->KeyHigh < arRHS.pReq->KeyHigh);
    }
};

void BSTIntrusiveRBTree_Insert_BGSTerrainChunk(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

struct Streamer
{
    uint8_t pad00000[0x13488];
    StreamRequest* pRoot;
    StreamRequest* pLowest;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    void BSResource_Streamer_ScheduleRequestList(StreamRequest*& apHead);
};

void Streamer::BSResource_Streamer_ScheduleRequestList(StreamRequest*& apHead)
{
    StreamRequest* preq = apHead;
    while (preq)
    {
        StreamRequest* pNext = preq->pRight;
        StreamRequest* pcurr;
        if (GetKey(preq) < GetKey(pLowest))
            pLowest = preq;
        BSTIntrusiveRBTree_Insert_BGSTerrainChunk(pRoot, preq, pcurr);
        preq = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BGSTerrainChunk

// @f4 0x1407c07a0  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_BGSTerrainChunk {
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

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

BSResource_StreamerTraits_StreamRequest* BSTIntrusiveRBTree_Search_BGSTerrainChunk(BSResource_StreamerTraits_StreamRequest* apTreeRoot, const TreeKey* const& arKey)
{
    BSResource_StreamerTraits_StreamRequest* pbestNode = 0;
    KeyRef kbest(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = kbest.key->KeyHigh == key.KeyHigh;
        bool sameLow = kbest.key->KeyLow == key.KeyLow;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk);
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
}   // namespace ns_BSTIntrusiveRBTree_Search_BGSTerrainChunk

// @f4 0x1407c08d0  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_BGSTerrainChunk {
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

HashKey** BSResource_REntryCache_Search_BGSTerrainChunk(BSResource_REntryCache* table, const HashKey* arID, HashKey* apTombstone)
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
}   // namespace ns_BSResource_REntryCache_Search_BGSTerrainChunk

// @f4 0x1407c0ae0  bsresource/bsresourcestreamer.h:222
namespace ns_BSResource_Streamer_TableFind_BGSTerrainChunk {
struct Entry { char pad[0x38]; uint64_t key; };

struct BSResource_Streamer {
    Entry* pTableA[0x400];
    char pad[0x13498 - 0x2000];
    Entry* pTombstone;
    uint32_t TableActive;
};

Entry* BSResource_Streamer_TableFind_BGSTerrainChunk(BSResource_Streamer* self, uint64_t apEntry)
{
    Entry* preq = 0;
    uint32_t active = self->TableActive;
    uint32_t idx = (apEntry >> 4) & 0x3ff;
    for (uint32_t count = 0x400; active != 0 && count != 0; --count) {
        Entry* e = self->pTableA[idx];
        if (!e) {
            active = 0;
        } else if (e == self->pTombstone) {
        } else if (e->key == apEntry) {
            preq = e;
            active = 0;
        } else {
            --active;
        }
        idx = (idx * 5 + 1) & 0x3ff;
    }
    return preq;
}
}   // namespace ns_BSResource_Streamer_TableFind_BGSTerrainChunk

// @f4 0x1407c0bf0  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSTerrainChunk {
// addr: 0x1414ae500
// src: reasoned

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSSafeSleep
{
    uint32_t uiCounter;
};

struct BSTAtomicValue_unsigned_int
{
    volatile long Value;
};

struct REntryCache
{
    BSTAtomicValue_unsigned_int Ctrl;
    bool TryAcquireWriteOrResetCtrl(BSSafeSleep& sleep);
};

bool REntryCache::TryAcquireWriteOrResetCtrl(BSSafeSleep& arSleeper)
{
    BSTAtomicValue_unsigned_int writeCtrl = { LONG_MIN };
    BSTAtomicValue_unsigned_int soleReaderCtrl = { 1 };
    const bool acquired =
        _InterlockedCompareExchange(&Ctrl.Value, writeCtrl.Value, soleReaderCtrl.Value) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(&Ctrl.Value);
        if (arSleeper.uiCounter < 10000)
        {
            ++arSleeper.uiCounter;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    else
    {
        _mm_mfence();
    }
    return acquired;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSTerrainChunk

// @f4 0x1407c0cb0  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_BGSTerrainChunk {
struct Object;

struct Object
{
	char pad00[0x13490];
	unsigned __int64 pLowest;
};

unsigned __int64 BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(unsigned __int64);
void BSTIntrusiveRBTree_Remove_BGSTerrainChunk(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest_BGSTerrainChunk(Object* apThis, unsigned __int64 apReq)
{
	if (apReq == apThis->pLowest)
	{
	unsigned __int64 bGSTerrainChunk = BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(apReq);
	apThis->pLowest = bGSTerrainChunk;
	}
	BSTIntrusiveRBTree_Remove_BGSTerrainChunk(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BGSTerrainChunk

// @f4 0x1407c0d20  bsresource/BSResourceEntryDB.h:1377
// Virtual slot 5 of BSResource::EntryDB<BGSBtrDB::DBTraits>: a stub that returns zero.
int BSResource_EntryDB_BGSBtrDB_DBTraits_UserFlush()
{
	return 0;
}

// @f4 0x1407c0d30  bsresource/BSResourceEntryDB.h:1551
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_WaitFor {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_BGSBtrDB(void* list, void* ref, void* owner);

struct BSResource_RHandleType
{
    void* pEntry;
};

struct BSResource_EntryDB_BGSBtrDB_DBTraits
{
    char pad[0x100];
    void* list;
};

int BSResource_EntryDB_BGSBtrDB_DBTraits_WaitFor(BSResource_EntryDB_BGSBtrDB_DBTraits* owner, BSResource_RHandleType* arHandle, bool abFlush, uint32_t auiMaxPriority)
{
    BSResource::ErrorCode eresult = BSResource::EC_NOT_EXIST;
    void* pentry = arHandle->pEntry;
    if (pentry)
    {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(pentry, abFlush, auiMaxPriority, owner))
        {
            BSResource_EntryDBBase_ForceLoadEntry_BGSBtrDB(&owner->list, pentry, owner);
        }
        uint32_t state = *(uint32_t*)((uint8_t*)pentry + 0xc) & 0x70000000;
        if (state == 0x30000000 || state == 0x40000000)
            eresult = BSResource::EC_NONE;
    }
    return eresult;
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_WaitFor

// @f4 0x142a67300  shared/distantterrain/BGSTerrainChunk.cpp:552
namespace ns_init_BGSBtrDB_BtrID {
extern unsigned char BtrID[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BGSBtrDB_BtrID()
{
    BSResource_ID_ctor_char_BSResourceID(BtrID, ".btr");
}
}   // namespace ns_init_BGSBtrDB_BtrID

// @f4 0x142a67320  shared/distantterrain/BGSTerrainChunk.cpp:43
namespace ns_init_DetailNormalTextureHandle {
void atexit_DetailNormalTextureHandle();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DetailNormalTextureHandle()
{
    atexit_atonexit(atexit_DetailNormalTextureHandle);
}
}   // namespace ns_init_DetailNormalTextureHandle

// @f4 0x142a67330  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTerrainChunk[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTerrainChunk()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTerrainChunk, 0);
}

// @f4 0x142a67340  shared/distantterrain/BGSTerrainChunk.cpp:42
namespace ns_init_NoiseTextureHandle {
void atexit_NoiseTextureHandle();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NoiseTextureHandle()
{
    atexit_atonexit(atexit_NoiseTextureHandle);
}
}   // namespace ns_init_NoiseTextureHandle

// @f4 0x142bbea80
namespace ns_atexit_DetailNormalTextureHandle {
struct EntryQueue {
    void BSResource_EntryQueue_Push_NiTexture(void* apEntry);
};

struct EntryDB {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void* DetailNormalTextureHandle;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void atexit_DetailNormalTextureHandle()
{
    void* pEntry = DetailNormalTextureHandle;
    if (pEntry) {
        EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_NiTexture(pEntry);
        }
    }
}
}   // namespace ns_atexit_DetailNormalTextureHandle

// @f4 0x142bbeae0
namespace ns_atexit_NoiseTextureHandle {
struct EntryQueue {
    void BSResource_EntryQueue_Push_NiTexture(void* apEntry);
};

struct EntryDB {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void* NoiseTextureHandle;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void atexit_NoiseTextureHandle()
{
    void* pEntry = NoiseTextureHandle;
    if (pEntry) {
        EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_NiTexture(pEntry);
        }
    }
}
}   // namespace ns_atexit_NoiseTextureHandle

// @f4 0x142bbeb40
namespace ns_atexit_BGSTerrainChunk_BGSTerrainChunk_chunkname {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTerrainChunk::BGSTerrainChunk::chunkname'

extern char chunkname;
void BSFixedString_dtor(void *object);

void atexit_BGSTerrainChunk_BGSTerrainChunk_chunkname() { BSFixedString_dtor(&chunkname); }
}   // namespace ns_atexit_BGSTerrainChunk_BGSTerrainChunk_chunkname

// @f4 0x142bbeb50
namespace ns_atexit_BGSTerrainChunk_BGSTerrainChunk_landname {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTerrainChunk::BGSTerrainChunk::landname'

extern char landname;
void BSFixedString_dtor(void *object);

void atexit_BGSTerrainChunk_BGSTerrainChunk_landname() { BSFixedString_dtor(&landname); }
}   // namespace ns_atexit_BGSTerrainChunk_BGSTerrainChunk_landname

// @f4 0x142bbeb60
namespace ns_atexit_BGSTerrainChunk_BGSTerrainChunk_watername {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTerrainChunk::BGSTerrainChunk::watername'

extern char watername;
void BSFixedString_dtor(void *object);

void atexit_BGSTerrainChunk_BGSTerrainChunk_watername() { BSFixedString_dtor(&watername); }
}   // namespace ns_atexit_BGSTerrainChunk_BGSTerrainChunk_watername
