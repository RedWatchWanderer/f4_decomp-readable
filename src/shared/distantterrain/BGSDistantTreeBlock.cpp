// Functions of shared/distantterrain/BGSDistantTreeBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x1407af6e0
namespace ns_BGSBttDB_DBTraits_Destroy {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct WaypointList {
    void BSTScatterTableBase_dtor_BGSDistantTreeBlock();
};

struct WaypointMap {
    void BSTScatterTableBase_dtor_BGSDistantTreeBlock_2();
};

struct PatrolData {
    __forceinline ~PatrolData() {
        map.BSTScatterTableBase_dtor_BGSDistantTreeBlock_2();
        list.BSTScatterTableBase_dtor_BGSDistantTreeBlock();
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void operator delete(void* memory) { GetMemoryManager()->Deallocate(memory, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unk14[0xc];
    WaypointList list;
    uint8_t unk21[0x2f];
    WaypointMap map;
};

struct PatrolHolder {
    void BGSBttDB_DBTraits_Destroy();

    PatrolData* data;
};

// Destroys the patrol data and clears the pointer.
void PatrolHolder::BGSBttDB_DBTraits_Destroy() {
    PatrolData* current = data;
    if (current) {
        delete current;
    }
    data = 0;
}
}   // namespace ns_BGSBttDB_DBTraits_Destroy

// @f4 0x1407af790
namespace ns_BGSBttDB_DBTraits_IsReleasable {
// Always true (a trivial override).
bool BGSBttDB_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace ns_BGSBttDB_DBTraits_IsReleasable

// @f4 0x1407af7a0
namespace ns_BGSBttDB_InitSDM {
extern "C" void BSResource_GetLocationRoot(void* self, int32_t value);
extern "C" void* BSResource_EntryDB_BGSBttDB_DBTraits_ctor(void* self);
extern "C" void BSResource_RegisterDBForExtension(uint32_t value, void* ptr);

extern "C" void* BSTSingletonSDMBase_pinstanceS_95;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_16;
extern "C" uint32_t BGSBttDB_BttID_part;

extern "C" void BGSBttDB_InitSDM()
{
    uint64_t local;
    BSResource_GetLocationRoot(&local, 0);
    void* ptr = BSTSingletonSDMBase_pinstanceS_95;
    if (ptr == nullptr) {
        ptr = BSResource_EntryDB_BGSBttDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_16);
        BSTSingletonSDMBase_pinstanceS_95 = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    BSResource_RegisterDBForExtension(BGSBttDB_BttID_part, BSTSingletonSDMBase_pinstanceS_95);
}
}   // namespace ns_BGSBttDB_InitSDM

// @f4 0x1407af800
namespace ns_BGSBttDB_KillSDM {
extern "C" void BSResource_UnregisterDBExtension(uint32_t a, void* b);
extern "C" void BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(void* self, void* arg);
extern "C" uint32_t BGSBttDB_BttID_part;
extern "C" void* BSTSingletonSDMBase_pinstanceS_95;

extern "C" void BGSBttDB_KillSDM()
{
    uint64_t local;
    BSResource_UnregisterDBExtension(BGSBttDB_BttID_part, &local);
    uint8_t* base = static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_95) + 0x100;
    uint64_t slot = reinterpret_cast<uint64_t>(base);
    uint8_t* rdi = base + 0x22600;
    uint64_t count = 0x80;
    do {
        BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(rdi, &slot);
        --count;
    } while (count != 0);
    void* rcx = BSTSingletonSDMBase_pinstanceS_95;
    if (rcx != nullptr) {
        void** vtbl = *static_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rcx, 0);
        BSTSingletonSDMBase_pinstanceS_95 = nullptr;
    }
}
}   // namespace ns_BGSBttDB_KillSDM

// @f4 0x1407af880
namespace ns_BGSBttDB_Request {
// BGSBttDB::Request, 0x1407af880 (408 bytes).
// Stand-ins for the BSResource types of BGSDistantTreeBlock.cpp (none of them is in include/ yet).

class BGSTerrainNode;
class BGSTerrainManager;
class BGSDistantTreeBlock;

enum ErrorCode
{
    EC_SUCCESS = 0,
    EC_NOTFOUND = 1,
    EC_BUSY = 6
};

// BSResource::ID
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock*, ...>>: one entry pointer
struct TreeBlockHandle
{
    BGSDistantTreeBlock* pEntry;
};

// BGSBttDB::DBTraits::ArgsType
struct TreeBlockArgs
{
    BGSTerrainNode* pNode;
    int iLevel;
};

// BSResource::REntryCache<EntryCacheTraits<BGSDistantTreeBlock*, ...>>: only its address is used
struct TreeBlockEntryCache
{
    void* unk00;
};

// src: PC_PDB_2019 (EntryDBBase<EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>>: 0x80 bytes after
// the IEntryDB part of EntryDB). Q14: the entry cache is a member of EntryDB right after this part; it is named here
// so that Request reaches it from its own this pointer.
class TreeBlockEntryDBBase
{
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    TreeBlockEntryCache Cache;

    __forceinline ErrorCode Request(TreeBlockHandle& arResult, BSResourceID* pID, const char* apPath, TreeBlockArgs& arArgs);
};

// src: PC_PDB_2019 (EntryDB<BGSBttDB::DBTraits>: the IEntryDB base part, 0x100 bytes, layout not read yet; then
// the EntryDBBase part at +0x100)
class TreeBlockEntryDB
{
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    unsigned __int64 unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    TreeBlockEntryDBBase Base;
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
BSResourceID* BSResource_ID_ctor_char(BSResourceID* pID, const char* apPath);
void BGSTerrainUtils_BuildTreeMeshFileName(char* apName, unsigned int auiSize, const char* apEditorID, short asCellX, short asCellY, int aiLevel);
BGSDistantTreeBlock* BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock(TreeBlockEntryCache* pCache, const BSResourceID* pID);
BGSDistantTreeBlock* BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd(TreeBlockEntryCache* pCache, const BSResourceID* pID, const void* apFunctor);
void BSResource_SDirectory2_GetReader(void** apReader);
bool BSResource_SDirectory2_Exists(void* pCursor, const BSResourceID* pID);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* pCursor);
void BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(TreeBlockHandle* pHandle, BGSDistantTreeBlock* pEntry);
ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(TreeBlockEntryDBBase* pBase, BGSDistantTreeBlock* pEntry, int* pAction, unsigned int auiFlags);
ErrorCode BSResource_EntryDBBase_QueueToStreamer_BGSDistantTreeBlock(TreeBlockEntryDBBase* pBase, const char* apName, BGSDistantTreeBlock* pEntry, unsigned int auiFlags, const TreeBlockArgs* pArgs);

// The body of EntryDBBase::Request, inlined into BGSBttDB::Request below.
__forceinline ErrorCode TreeBlockEntryDBBase::Request(TreeBlockHandle& arResult, BSResourceID* pID, const char* apPath, TreeBlockArgs& arArgs)
{
    ErrorCode e = EC_NOTFOUND;
    BGSDistantTreeBlock* pEntry = BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock(&Cache, pID);
    if (pEntry == nullptr)
    {
        // BSTSmartPointer<SDirectory2::Cursor> (pointer-sized); its destructor is the ReleaseReader call below
        void* pReader;
        BSResource_SDirectory2_GetReader(&pReader);
        if (BSResource_SDirectory2_Exists(pReader, pID))
        {
            // the retrieve lambda captures the reader smart pointer by reference: the closure is that one pointer
            void* Retrieve = &pReader;
            pEntry = BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd(&Cache, pID, &Retrieve);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(pReader);
    }
    if (pEntry)
    {
        if (arResult.pEntry == pEntry)
            BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(&arResult, nullptr);

        int iAction = 0;
        e = BSResource_EntryDBBaseUtil_RequestEntryAction(this, pEntry, &iAction, 0);
        BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(&arResult, pEntry);
        if (iAction == 1)
            e = BSResource_EntryDBBase_QueueToStreamer_BGSDistantTreeBlock(this, apPath, pEntry, 0, &arArgs);

        if (e == EC_BUSY)
            BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return e;
}

// src: PC_PDB_2019 (class BGSTerrainManager: constructed with the TESWorldSpace*)
class BGSTerrainManager
{
public:
    void* unk00;
    TESForm* pWorld;
};

// src: PC_PDB_2019 (class BGSTerrainNode, 80 bytes; the five handles are BSResource::RHandleType<...> objects,
// each one entry pointer: BGSTerrainChunk, BGSDistantObjectBlock, BGSDistantTreeBlock, BGSTerrainChunk, BGSDistantObjectBlock)
class BGSTerrainNode
{
public:
    BGSTerrainManager* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

extern TreeBlockEntryDB* BSTSingletonSDMBase_pinstanceS_95;

namespace BGSBttDB
{
// src: PC_PDB_2019 0x1407af880
ErrorCode Request(TreeBlockHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY)
{
    char name[0x104];
    BGSTerrainUtils_BuildTreeMeshFileName(name, 0x104, apNode->pManager->pWorld->GetFormEditorID(), asCellX, asCellY, aiLevel);

    TreeBlockArgs kArgs;
    kArgs.pNode = apNode;
    kArgs.iLevel = aiLevel;

    TreeBlockEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_95;

    BSResourceID kID;
    BSResourceID* pID = BSResource_ID_ctor_char(&kID, name + 5);

    ErrorCode ec = pDB->Base.Request(arResult, pID, name + 5, kArgs);
    if (ec != EC_SUCCESS && ec != EC_BUSY)
        BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(&arResult, nullptr);
    return ec;
}
}
}   // namespace ns_BGSBttDB_Request

// @f4 0x1407afa20
namespace ns_BGSDistantTreeBlock_ctor {
// addr: 0x1407afa20
// src: public symbol names and reasoned layout

extern const unsigned char BSTScatterTableKernel_deadbeef_161[];
extern const unsigned char BSTScatterTableKernel_deadbeef_162[];
extern uint32_t BGSDistantTreeBlock_uiLevel;
extern void BSTArrayHeapAllocator_ctor(void* p);
extern void BSTArrayBase_ctor(void* p);

struct Table {
    uint8_t head[0xc];
    uint8_t a[8];
    uint32_t b;
    const void* alloc;
    uint8_t mid[8];
    uint8_t c[8];
    Table(const void* p) {
        alloc = p;
        *(uint64_t*)a = 0;
        b = 0;
        *(uint64_t*)c = 0;
    }
};

struct Alloc {
    BSTArrayHeapAllocator a;
    Alloc() { BSTArrayHeapAllocator_ctor(this); }
};

struct Base {
    BSTArrayBase a;
    Base() { BSTArrayBase_ctor(this); }
};

struct TreeBlock {
    Alloc allocator;
    Base base;
    uint8_t pad14[4];
    Table t1;
    Table t2;
    void* f78;
    uint16_t f80;
    uint8_t f82;
    TreeBlock(void* node, uint32_t level);
};

TreeBlock::TreeBlock(void* node, uint32_t level)
    : t1(BSTScatterTableKernel_deadbeef_161), t2(BSTScatterTableKernel_deadbeef_162) {
    f78 = node;
    f80 = 0;
    f82 = 1;
    BGSDistantTreeBlock_uiLevel = level;
}
}   // namespace ns_BGSDistantTreeBlock_ctor

// @f4 0x1407afab0
namespace ns_BGSDistantTreeBlock_dtor {
extern "C" void BSTScatterTableBase_dtor_BGSDistantTreeBlock_2(void* self);
extern "C" void BSTScatterTableBase_dtor_BGSDistantTreeBlock(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void BGSDistantTreeBlock_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_BGSDistantTreeBlock_2(p + 0x50);
    BSTScatterTableBase_dtor_BGSDistantTreeBlock(p + 0x20);
    if (*reinterpret_cast<void**>(p) != nullptr) {
        BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(p));
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
    }
    BSTArrayBase_dtor(p + 0x10);
    BSTArrayHeapAllocator_dtor(p);
}
}   // namespace ns_BGSDistantTreeBlock_dtor

// @f4 0x1407afe10
namespace ns_BGSDistantTreeBlock_AddType {
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BGSDistantTreeBlock
{
public:
    struct TreeType
    {
        char data[0x28];
    };

    static void AddType(const TreeType& type);

private:
    static void AllocateStaticDataForTreeType(TreeType& type);
};

// The registered tree types.
extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> BGSDistantTreeBlock_TreeTypes;

// src: PC_PDB_2019 0x1407afe10
void BGSDistantTreeBlock::AddType(const TreeType& type)
{
    uint32_t previousContext = etMemContextS_2;
    etMemContextS_2 = 0x53;
    BGSDistantTreeBlock_TreeTypes.Add(type);
    AllocateStaticDataForTreeType(BGSDistantTreeBlock_TreeTypes[BGSDistantTreeBlock_TreeTypes.size - 1]);
    etMemContextS_2 = previousContext;
}
}   // namespace ns_BGSDistantTreeBlock_AddType

// @f4 0x1407b0040
namespace ns_BGSDistantTreeBlock_OnLoadFinished {
struct Local10;
struct Local8;
struct Object;
struct Type3_78;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Object
{
	char pad00[0x78];
	Type3_78* p78;
	unsigned char u80;
};

struct Type3_78
{
	unsigned __int64 u0;
	char pad08[0x40];
	short u48;
	short u4a;
};

extern __declspec(thread) unsigned int etMemContextS_2;
void BGSTerrainManager_SetNeedsImmediateUpdate(unsigned __int64, void*, void*);

void BGSDistantTreeBlock_OnLoadFinished(Object* apThis)
{
	Local8 kLocal8;
	Local10 kLocal10;
	unsigned int v0 = etMemContextS_2;
	etMemContextS_2 = 0x53;
	apThis->u80 = 1;
	Type3_78* v1 = apThis->p78;
	kLocal8.u0 = apThis->p78->u4a;
	kLocal10.u0 = v1->u48;
	BGSTerrainManager_SetNeedsImmediateUpdate(v1->u0, &kLocal10, &kLocal8);
	etMemContextS_2 = v0;
}
}   // namespace ns_BGSDistantTreeBlock_OnLoadFinished

// @f4 0x1407b03a0
namespace ns_BGSDistantTreeBlock_Detach {
void BGSDistantTreeBlock_ClearTrees();

void BGSDistantTreeBlock_Detach(void)
{
    BGSDistantTreeBlock_ClearTrees();
    return;
}
}   // namespace ns_BGSDistantTreeBlock_Detach

// @f4 0x1407b03b0
namespace ns_BGSDistantTreeBlock_CompressInstance {
struct Object;
struct Arg1;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	unsigned int u14;
	char pad18[0x4];
	unsigned char u1c;
};

struct Arg1
{
	unsigned int u0;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned char ue;
};

unsigned short BSUtilities_ConvertFloatToHalf(float);

void BGSDistantTreeBlock_CompressInstance(Object* apThis, Arg1* apArg1)
{
	unsigned short r0 = BSUtilities_ConvertFloatToHalf(apThis->f0);
	apArg1->u4 = (unsigned short)r0;
	unsigned __int64 v0 = r0;
	unsigned short r1 = BSUtilities_ConvertFloatToHalf(apThis->f4);
	apArg1->u6 = (unsigned short)r1;
	unsigned __int64 v1 = r1;
	unsigned short r2 = BSUtilities_ConvertFloatToHalf(apThis->f8);
	apArg1->u8 = (unsigned short)r2;
	unsigned __int64 v2 = r2;
	unsigned short r3 = BSUtilities_ConvertFloatToHalf(apThis->f10);
	apArg1->uc = (unsigned short)r3;
	unsigned __int64 v3 = r3;
	float v4 = apThis->fc;
	unsigned short r4 = BSUtilities_ConvertFloatToHalf(v4);
	apArg1->ua = (unsigned short)r4;
	apArg1->u0 = apThis->u14;
	unsigned char v5 = apThis->u1c;
	apArg1->ue = (unsigned char)v5;
}
}   // namespace ns_BGSDistantTreeBlock_CompressInstance

// @f4 0x1407b0430
namespace ns_BGSDistantTreeBlock_ExpandInstance {
float BSUtilities_ConvertHalfToFloat(uint32_t);

uint32_t BGSDistantTreeBlock_ExpandInstance(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    const float callResult1 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value1));
    *reinterpret_cast<float*>(arg2) = callResult1;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg1 + 0x6);
    const float callResult2 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value4));
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg1 + 0x8);
    const float callResult3 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value7));
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    const uint16_t value10 = *reinterpret_cast<const uint16_t*>(arg1 + 0xc);
    const float callResult4 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value10));
    *reinterpret_cast<float*>(arg2 + 0x10) = callResult4;
    const uint16_t value13 = *reinterpret_cast<const uint16_t*>(arg1 + 0xa);
    const float callResult5 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value13));
    *reinterpret_cast<float*>(arg2 + 0xc) = callResult5;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = value16;
    const uint8_t value18 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    return static_cast<uint32_t>(value18);
}
}   // namespace ns_BGSDistantTreeBlock_ExpandInstance

// @f4 0x1407b0940
namespace ns_BGSDistantTreeBlock_UpdateShaderProperties {
extern "C" void BGSDistantTreeBlock_SetupInstanceVB(void* self, void* item);

struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Cls_item {
    void* unk00;
    uint8_t unk08[0x1c];
    uint8_t unk24;
};

struct Cls_sub {
    uint8_t unk00[0x180];
    uint32_t unk180;
};

extern "C" void BGSDistantTreeBlock_UpdateShaderProperties(Cls* self)
{
    uint32_t i = 0;
    if (self->count <= i) {
        return;
    }
    do {
        Cls_item* item = static_cast<Cls_item*>(self->data[i]);
        if (item->unk24 == 0) {
            Cls_sub* sub = static_cast<Cls_sub*>(item->unk00);
            if (sub != nullptr && sub->unk180 > 0) {
                void** vtbl = *reinterpret_cast<void***>(sub);
                reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x238 / 8])(sub, 0);
                BGSDistantTreeBlock_SetupInstanceVB(self, item);
            }
        }
        ++i;
    } while (i < self->count);
}
}   // namespace ns_BGSDistantTreeBlock_UpdateShaderProperties

// @f4 0x1407b09c0
namespace ns_BGSDistantTreeBlock_UpdateTreeVisibility {
// A part of a base object: flags at +0x108 (bit 0).
struct B09C0Part {
    char unk000[0x108];   // 000
    uint8_t flags;        // 108
};

// The type data of a base object: its kind at +0x44.
struct B09C0TypeData {
    char unk00[0x44];     // 00
    uint8_t kind;         // 44
};

// A base object: form flags at +0x10 (bits 5 and 11) and type data at +0xB8; slot 140 (vtable offset 0x460) gives
// its part.
class B09C0Base {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual B09C0Part* GetPart();  // 140

    char unk08[0x08];             // 08
    uint32_t flags;               // 10
    char unk14[0xA4];             // 14
    B09C0TypeData* typeData;      // B8
};

// A form as looked up: slot 51 (vtable offset 0x198) gives its base object.
class B09C0Form {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual B09C0Base* GetBase();  // 51
};

// A slot of a group (16 bytes): the form id and a cached flag at +0x0E.
struct B09C0Slot {
    uint32_t formID;      // 00
    char unk04[0x0A];     // 04
    uint8_t flag;         // 0E
    char unk0F[0x01];     // 0F
};

// A group of slots: the slots at +0x08, their count at +0x18 and a dirty flag at +0x24.
struct B09C0Group {
    char unk00[0x08];     // 00
    B09C0Slot* slots;     // 08
    char unk10[0x08];     // 10
    uint32_t count;       // 18
    char unk1C[0x08];     // 1C
    uint8_t clean;        // 24
};

// The owner of the groups: the groups, their count and a clean flag at +0x82.
struct B09C0Owner {
    B09C0Group** groups;  // 00
    char unk08[0x08];     // 08
    uint32_t count;       // 10
    char unk14[0x6E];     // 14
    uint8_t clean;        // 82
};

// The data handler: the number of loaded files at +0xFD0.
struct B09C0DataHandler {
    char unk000[0xFD0];   // 000
    uint32_t fileCount;   // FD0
};

extern B09C0DataHandler* BSTSingletonSDMBase_pinstanceS_17;  // the data handler

B09C0Form* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up

// Whether a bit is set.
inline bool B09C0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// src: reasoned name (refreshes cached slot flags; the real name is not known yet).
// For every slot of every group: finds the slot's base object (trying the form id under each loaded file index), then
// sets the slot's flag when the base is of kind 8 without its part's bit 0, or has form flag 11 or 5. A changed flag
// marks the group dirty; any set flag marks the owner dirty.
void BGSDistantTreeBlock_UpdateTreeVisibility(B09C0Owner* owner)
{
    for (uint32_t i = 0; i < owner->count; ++i) {
        B09C0Group* group = owner->groups[i];
        for (uint32_t j = 0; j < group->count; ++j) {
            B09C0Slot* slot = &group->slots[j];
            B09C0Base* base = NULL;
            for (uint32_t file = 0; file < BSTSingletonSDMBase_pinstanceS_17->fileCount && !base; ++file) {
                B09C0Form* form = TESForm_GetFormByNumericID((slot->formID & 0xFFFFFF) | (file << 24));
                base = form ? form->GetBase() : NULL;
            }
            const uint8_t old = slot->flag;
            bool flag = false;
            if (base) {
                if (base->GetPart() && !B09C0Bit(base->GetPart()->flags, 0)) {
                    if (base->typeData->kind == 8) {
                        flag = true;
                    }
                }
                if (B09C0Bit(base->flags, 11) || B09C0Bit(base->flags, 5)) {
                    flag = true;
                }
            }
            if (static_cast<uint8_t>(flag) != old) {
                slot->flag = flag;
                group->clean = 0;
            }
            if (flag) {
                owner->clean = 0;
            }
        }
    }
}
}   // namespace ns_BGSDistantTreeBlock_UpdateTreeVisibility

// @f4 0x1407b0b50
namespace ns_BGSDistantTreeBlock_CullTrees {
struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" void BGSDistantTreeBlock_CullTrees(Cls* self, uint8_t flag)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            void* obj = *reinterpret_cast<void**>(item);
            if (obj != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(obj);
                typedef void (*Fn)(void*, uint8_t);
                Fn fn = reinterpret_cast<Fn>(vtbl[0x2d]);
                fn(obj, flag);
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace ns_BGSDistantTreeBlock_CullTrees

// @f4 0x1407b0fd0
namespace ns_BGSDistantTreeBlock_AllocateStaticDataForTreeType {
extern __declspec(thread) unsigned etMemContextS_2;
struct ScrapHeap {
  void *Allocate(size_t bytes, size_t alignment);
  void Deallocate(void *);
};
struct MemoryManager {
  void UpdateInitState(unsigned *);
  ScrapHeap *GetThreadScrapHeap();
};
extern unsigned MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  void restore() const { etMemContextS_2 = previous; }
};
struct Point {
  float x, y, z;
  Point &operator=(const Point &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  Point(float x, float y, float z) : x(x), y(y), z(z) {}
};
struct TexCoord {
  float u, v;
  void set(float a, float b) {
    u = a;
    v = b;
  }
};
struct Geometry {
  virtual ~Geometry();
  virtual void DeleteThis();
  long references;
  unsigned release() {
    unsigned remaining = _InterlockedDecrement(&references);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
extern Geometry *BSGraphics_Utility_CreateTriShape(unsigned triangles, unsigned short *indices,
                               unsigned vertices, Point *positions,
                               TexCoord *uv, void *, void *, void *, void *,
                               void *, void *, void *, void *, void *, void *,
                               bool);
struct GeometryRef {
  Geometry *ptr;
  void operator=(Geometry *mesh) {
    Geometry *old = ptr;
    if (old != mesh) {
      if (mesh)
        _InterlockedIncrement(&mesh->references);
      ptr = mesh;
      if (old)
        old->release();
    }
  }
};
struct CrossedQuads {
  unsigned flags;
  float width, height, left, top, right, bottom;
  GeometryRef geometry;
};

void BGSDistantTreeBlock_AllocateStaticDataForTreeType(CrossedQuads *quads) {
  Point *positions;
  TexCoord *uv;
  unsigned short *indices;
  MemoryContext context(83);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
  ScrapHeap *heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
  positions = static_cast<Point *>(heap->Allocate(8 * sizeof(Point), 8));
  uv = static_cast<TexCoord *>(heap->Allocate(8 * sizeof(TexCoord), 8));
  indices = static_cast<unsigned short *>(
      heap->Allocate(12 * sizeof(unsigned short), 8));
  float half = quads->width * .5f, height = quads->height;
  float left = quads->left, top = quads->top, right = quads->right,
        bottom = quads->bottom;
  positions[0] = Point(-half, 0, height);
  uv[0].set(left, top);
  positions[1] = Point(half, 0, height);
  uv[1].set(right, top);
  positions[2] = Point(-half, 0, 0);
  uv[2].set(left, bottom);
  positions[3] = Point(half, 0, 0);
  uv[3].set(right, bottom);
  positions[4] = Point(0, -half, height);
  uv[4].set(left, top);
  positions[5] = Point(0, half, height);
  uv[5].set(right, top);
  positions[6] = Point(0, -half, 0);
  uv[6].set(left, bottom);
  positions[7] = Point(0, half, 0);
  uv[7].set(right, bottom);
  unsigned short base = 0;
  for (unsigned i = 0; i < 2; ++i) {
    indices[i * 6] = base;
    indices[i * 6 + 1] = base + 1;
    indices[i * 6 + 2] = base + 2;
    indices[i * 6 + 3] = base + 1;
    indices[i * 6 + 4] = base + 3;
    indices[i * 6 + 5] = base + 2;
    base += 4;
  }
  Geometry *mesh = BSGraphics_Utility_CreateTriShape(4, indices, 8, positions, uv, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, false);
  quads->geometry = mesh;
  heap->Deallocate(indices);
  heap->Deallocate(uv);
  heap->Deallocate(positions);
  context.restore();
}
}   // namespace ns_BGSDistantTreeBlock_AllocateStaticDataForTreeType

// @f4 0x1407b14d0
namespace ns_lambda_077a64ac_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_077a64ac_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_077a64ac_operator_call

// @f4 0x1407b1550
namespace ns_lambda_6449f72f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6449f72f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_6449f72f_operator_call

// @f4 0x1407b1640
namespace ns_lambda_d3e76b28_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_d3e76b28_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_d3e76b28_operator_call

// @f4 0x1407b1660
namespace ns_lambda_d3e76b28_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d3e76b28_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_d3e76b28_helper_func_cdecl

// @f4 0x1407b16f0
namespace ns_lambda_eee13135_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eee13135_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_eee13135_operator_call

// @f4 0x1407b1740
namespace ns_lambda_eee13135_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eee13135_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_eee13135_helper_func_cdecl

// @f4 0x1407b17c0
namespace ns_BSResource_REntryCache_Acquire_BGSDistantTreeBlock {
// DistantTree entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x1407b17c0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ResourceID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DistantTreeEntry;
struct DistantTreeEntryCache;

extern DistantTreeEntry BSResource_REntryCache_deadbeef_13;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* memory);
void BSResource_EntryBase_ctor_BSResource_ID(DistantTreeEntry* entry, const ResourceID& id);
DistantTreeEntry** BSResource_REntryCache_Search_BGSDistantTreeBlock(const DistantTreeEntryCache* cache, const ResourceID& id, const DistantTreeEntry* tombstone);
DistantTreeEntry* BSResource_REntryCache_Create_BGSDistantTreeBlock(DistantTreeEntryCache* cache, const ResourceID& id);
void BSResource_REntryCache_RemoveTombstones_BGSDistantTreeBlock(DistantTreeEntryCache* cache);

struct DistantTreeEntry {
    ResourceID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t treeBlock;
    uint64_t loadState;
    uint32_t flags;

    DistantTreeEntry* Construct(const ResourceID& arID)
    {
        BSResource_EntryBase_ctor_BSResource_ID(this, arID);
        treeBlock = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(DistantTreeEntry** appTable, uint32_t auiSize, DistantTreeEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct DistantTreeEntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    DistantTreeEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void LockRead(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    DistantTreeEntry* BSResource_REntryCache_Acquire_BGSDistantTreeBlock(const ResourceID& arID, void (&arFunctor)(const DistantTreeEntry&));
};

DistantTreeEntry* DistantTreeEntryCache::BSResource_REntryCache_Acquire_BGSDistantTreeBlock(const ResourceID& arID, void (&arFunctor)(const DistantTreeEntry&))
{
    DistantTreeEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        LockRead(kWait);
        DistantTreeEntry** ppEntry = BSResource_REntryCache_Search_BGSDistantTreeBlock(this, arID, &BSResource_REntryCache_deadbeef_13);
        uint32_t uiTombstone = 0;
        if (ppEntry) {
            DistantTreeEntry* pExisting = *ppEntry;
            uiTombstone = pExisting == &BSResource_REntryCache_deadbeef_13;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = BSResource_REntryCache_Create_BGSDistantTreeBlock(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        BSResource_REntryCache_RemoveTombstones_BGSDistantTreeBlock(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppEntry = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            DistantTreeEntry** ppNewTable = static_cast<DistantTreeEntry**>(BSResource_DAP_Allocate(uiNewSize * sizeof(DistantTreeEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(DistantTreeEntry*));
            for (uint32_t i = 0; i < TableSize; ++i) {
                DistantTreeEntry* pOld = ppTable[i];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_13)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(DistantTreeEntry));
            pEntry = pMemory ? static_cast<DistantTreeEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            BSResource_DAP_Deallocate(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace ns_BSResource_REntryCache_Acquire_BGSDistantTreeBlock

// @f4 0x1407b1b50
namespace ns_BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager&>(MemoryManager_Instance_cbuffer);
    }
};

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

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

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

extern "C" void* BSResource_EntryBase_ctor_BSResource_ID(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones_BGSDistantTreeBlock(void* apThis);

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
            BSResource_EntryBase_ctor_BSResource_ID(p, arID);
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
    BGSDistantTreeBlock*,
    BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_13;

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

// src: PC_PDB_2019 0x1407b1b50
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

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_13);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &BSResource_REntryCache_deadbeef_13);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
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
                        BSResource_REntryCache_RemoveTombstones_BGSDistantTreeBlock(this);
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
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_13) {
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
}   // namespace ns_BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd

// @f4 0x1407b1ff0
namespace ns_BSTScatterTableKernel_GetAt_BGSDistantTreeBlock {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSDistantTreeBlock(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSDistantTreeBlock

// @f4 0x1407b2060
namespace ns_BSTIntrusiveRBTree_Iterate_BGSDistantTreeBlock {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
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
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BGSDistantTreeBlock

// @f4 0x1407b20d0
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSDistantTreeBlock_InstanceData_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int_BGSDistantTreeBlock_InstanceData_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSDistantTreeBlock_InstanceData_bool

// @f4 0x1407b2190
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSDistantTreeBlock_TreeGroup_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int_BGSDistantTreeBlock_TreeGroup_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSDistantTreeBlock_TreeGroup_bool

// @f4 0x1407b2250
namespace ns_NiBinaryStreamLoad_unsigned_int {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void NiBinaryStreamLoad_unsigned_int(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace ns_NiBinaryStreamLoad_unsigned_int

// @f4 0x1407b2270
namespace ns_NiBinaryStreamLoad_float {
struct OutputStream
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual size_t WriteBytes(const void* data, size_t size);

    size_t bytesWritten;

    void NiBinaryStreamLoad_float(const uint32_t* values, uint32_t count);
};

void OutputStream::NiBinaryStreamLoad_float(const uint32_t* values, uint32_t count)
{
    bytesWritten += WriteBytes(values, static_cast<size_t>(count) * sizeof(*values));
}
}   // namespace ns_NiBinaryStreamLoad_float

// @f4 0x1407b2290
namespace ns_NiBinaryStreamLoad_NiPointer_BSTriShape {
// The same machine code as NiBinaryStreamLoad<unsigned___int64>(NiBinaryStream&,unsigned___int64*,uint) (0x141bb1730); the declarations below are named after that copy's types.

// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
void NiBinaryStreamLoad_NiPointer_BSTriShape(NiBinaryStream& stream, uint64_t* values, uint32_t count)
{
    stream.Read(values, count * sizeof(uint64_t));
}
}   // namespace ns_NiBinaryStreamLoad_NiPointer_BSTriShape

// @f4 0x1407b22b0
namespace ns_NiStreamLoadBinary_unsigned_int_NiBinaryStream_u_int {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void NiStreamLoadBinary_unsigned_int_NiBinaryStream_u_int(Object* object, uint64_t value)
{
    uint64_t result = object->unknown028(value, 4);
    object->total += result;
}
}   // namespace ns_NiStreamLoadBinary_unsigned_int_NiBinaryStream_u_int

// @f4 0x1407b22d0
namespace ns_NiStreamLoadBinary_float_NiBinaryStream_float {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadBinary_float_NiBinaryStream_float(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadBinary_float_NiBinaryStream_float

// @f4 0x1407b22f0
namespace ns_NiStreamLoadBinary_NiPointer_BSTriShape {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void NiStreamLoadBinary_NiPointer_BSTriShape(void* buffer);
};

// Reads 8 bytes and moves on by what was read.
void Stream::NiStreamLoadBinary_NiPointer_BSTriShape(void* buffer)
{
    position += Read(buffer, 8);
}
}   // namespace ns_NiStreamLoadBinary_NiPointer_BSTriShape

// @f4 0x1407b2310
namespace ns_BSResource_EntryBucketQueue_Process_lambda_91b0d3ee {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_TES_3(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_TES_3(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_91b0d3ee

// @f4 0x1407b2400
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock(TreeNode** root, TreeNode* node);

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
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock_2(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock

// @f4 0x1407b2540
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock_2 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock_2(TreeNode** root, TreeNode* node);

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
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock_2

// @f4 0x1407b2680
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantTreeBlock {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantTreeBlock(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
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
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantTreeBlock

// @f4 0x1407b27d0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantTreeBlock_2 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantTreeBlock_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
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
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantTreeBlock_2

// @f4 0x1407b2920
namespace ns_BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock

// @f4 0x1407b2990
namespace ns_BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock_2 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSDistantTreeBlock_2

// @f4 0x1407b2a00
namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock

// @f4 0x1407b2b70
namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2

// @f4 0x1407b2ce0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSDistantTreeBlock {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSDistantTreeBlock(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSDistantTreeBlock(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSDistantTreeBlock(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSDistantTreeBlock(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSDistantTreeBlock

// @f4 0x1407b2d70
namespace ns_BSTScatterTableBase_SetAtImpl_BGSDistantTreeBlock_2 {
struct TableValue;
struct InsertPolicy;

struct ScatterEntry
{
    uint32_t key;
    TableValue* value;
    ScatterEntry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2(ScatterEntry* storage, uint32_t hash, const uint32_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2();
    bool BSTScatterTableBase_SetAtImpl_BGSDistantTreeBlock_2(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_BGSDistantTreeBlock_2(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value)
{
    uint32_t hashResult;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hashResult, key, 0);
    const uint32_t hash = hashResult;

    bool inserted = BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2(buckets, hash, key, policy, value);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2();
        inserted = BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2(buckets, hash, key, policy, value);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSDistantTreeBlock_2

// @f4 0x1407b2e30
namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_ctor

// @f4 0x1407b2e50
namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_ctor

// @f4 0x1407b2e70
namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_ctor

// @f4 0x1407b2f50
namespace ns_BSTObjectArena_ctor_BGSDistantTreeBlock {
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

void* BSTObjectArena_ctor_BGSDistantTreeBlock(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BGSDistantTreeBlock

// @f4 0x1407b3140
namespace ns_BSResource_Entry_ctor_BGSDistantTreeBlock {
void BSResource_EntryBase_ctor_BSResource_ID(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_BGSDistantTreeBlock(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResource_ID(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BGSDistantTreeBlock

// @f4 0x1407b31a0
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BGSDistantTreeBlock(void* p);
extern "C" uint8_t BSResource_EntryDB_BGSBttDB_DBTraits_vftable[];

struct _1407b31a0_Derived;
extern "C" _1407b31a0_Derived* BSTSingletonSDMBase_pinstanceS_95;

struct _1407b31a0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407b31a0_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _1407b31a0_Base1 {
    uint8_t pad[0x23280];
    _1407b31a0_Base1() { BSResource_EntryDBBase_ctor_BGSDistantTreeBlock(this); }
};

struct _1407b31a0_Base2 {
    uint64_t val;
};

struct _1407b31a0_Derived : public _1407b31a0_Base0, public _1407b31a0_Base1, public _1407b31a0_Base2 {
    // src: reasoned name
    _1407b31a0_Derived();
};

_1407b31a0_Derived::_1407b31a0_Derived() {
    _1407b31a0_Base2* b = (_1407b31a0_Base2*)((char*)this + 0x23380);
    BSTSingletonSDMBase_pinstanceS_95 = b ? (_1407b31a0_Derived*)((char*)b - 0x23380) : 0;
    vtbl = BSResource_EntryDB_BGSBttDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_ctor

// @f4 0x1407b3210
namespace ns_BSResource_EntryDBBase_ctor_BGSDistantTreeBlock {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_2(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor_BGSDistantTreeBlock(void* streamer);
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
    uint8_t raw[0x22500];
    Streamer() { BSResource_Streamer_ctor_BGSDistantTreeBlock(this); }
};

struct EntryDBBase {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache kCache;
    uint8_t padA8[0x58];
    Streamer kStreamer;
    Queue aQueues[128];
    uint32_t uiCur;

    EntryDBBase();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1407b3210
EntryDBBase::EntryDBBase()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ctor_BGSDistantTreeBlock

// @f4 0x1407b3300
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDistantTreeBlock {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantTreeBlock(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDistantTreeBlock(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantTreeBlock(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDistantTreeBlock

// @f4 0x1407b3320
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantTreeBlock {
struct _1407b3320_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1407b3320_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1407b3320_Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1407b3320_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock(_1407b3320_Ring* r, _1407b3320_Entry* e);

struct LockFreeEntryMap {
    _1407b3320_Entry entries[1024];
    _1407b3320_Ring ring1;
    _1407b3320_Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 1024; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantTreeBlock

// @f4 0x1407b3500
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDistantTreeBlock {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDistantTreeBlock();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDistantTreeBlock()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDistantTreeBlock

// @f4 0x1407b3540
namespace ns_BSResource_REntryCache_ctor_BGSDistantTreeBlock {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_BGSDistantTreeBlock

// @f4 0x1407b35b0
namespace ns_BSResource_Streamer_ctor_BGSDistantTreeBlock {
extern char BSResource_Streamer_deadbeef_7;
void* memset_2(void* dst, int value, size_t size);

struct LockFreeEntryMap
{
    LockFreeEntryMap() throw();
    char data[0x18400];
};

struct Slot_BSFixedString_ctor_void
{
    Slot_BSFixedString_ctor_void() throw();
    uint64_t data;
};

struct Bucket
{
    Bucket() throw() : head(0), count(0) {}

    void* head;             // 0x00
    int count;              // 0x08
    Slot_BSFixedString_ctor_void slot;    // 0x10
};

struct Head
{
    Head() throw() : value(0) {}
    int value;
    char pad[0x3c];
};

struct Cursor
{
    Cursor() throw() : first(-1), second(-1) {}
    int64_t first;
    int64_t second;
};

struct Counters
{
    Counters() throw() : a(0), b(0), c(0), d(0), e(0), f(0), g(0) {}
    int64_t a, b, c, d, e, f;
    int g;
};

struct Tail
{
        int64_t a;
    int64_t b;
    char* c;
    int d;
};

struct EntryTable
{
    EntryTable() throw();

    char table[0x4000];                                 // 0x0000
    LockFreeEntryMap map;                     // 0x4000
    Bucket buckets[0x400];                    // 0x1c400
    Head head;                                // 0x22400
    Cursor cursor;                            // 0x22440
    Counters counters;                        // 0x22450
    Tail tail;
};

EntryTable::EntryTable() throw()
{
    tail.a = 0;
    tail.c = &BSResource_Streamer_deadbeef_7;
    tail.b = 0;
    tail.d = 0;
    cursor.first = 0;
    cursor.second = 0;
    memset_2(this, 0, 0x4000);
}
}   // namespace ns_BSResource_Streamer_ctor_BGSDistantTreeBlock

// @f4 0x1407b36a0
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFixedString_BGSBttDB_DBTraits_ArgsType {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BSFixedString_BGSBttDB_DBTraits_ArgsType(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 16) - 0x8) = value3;
    BSFixedString_ctor_BSFixedString((arg1 + 16));
    return arg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFixedString_BGSBttDB_DBTraits_ArgsType

// @f4 0x1407b36d0
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSDistantTreeBlock {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BGSDistantTreeBlock(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 16) - 0x8) = value3;
    BSFixedString_ctor_BSFixedString((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSDistantTreeBlock

// @f4 0x1407b3700
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_void_BGSDistantTreeBlock {
void BSFixedString_ctor_void(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_void_BGSDistantTreeBlock(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSFixedString_ctor_void((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_void_BGSDistantTreeBlock

// @f4 0x1407b37b0
namespace ns_BGSDistantTreeBlock_TreeGroup_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSDistantTreeBlock {
// The distant trees of one kind in a block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TreeGroup {
public:
    TreeGroup();

    void* tree;
    BSTArray instances;
};

// src: modding community (Buffout 4 PDB)
TreeGroup::TreeGroup() : tree(0)
{
}
}
}   // namespace ns_BGSDistantTreeBlock_TreeGroup_ctor

// @f4 0x1407b3850
namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_dtor {
struct BGSDistantTreeBlock_TreeGroup;  // BGSDistantTreeBlock::TreeGroup
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDistantTreeBlock::TreeGroup*, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDistantTreeBlock_TreeGroupPtrArray::BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_dtor

// @f4 0x1407b3890
namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_dtor {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDistantTreeBlock_InstanceDataArray::BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_dtor

// @f4 0x1407b38d0
namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class RefCounted
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long count;
};

struct Entry
{
    char pad[0x20];
    RefCounted* object;
    ~Entry() throw()
    {
        RefCounted* p = object;
        if (p && AtomicDecrement(&p->count) == 0)
            p->DeleteThis();
    }
};

class EntryArray_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_dtor : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~EntryArray_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_dtor() throw();
};

EntryArray_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_dtor::~EntryArray_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_dtor() throw()
{
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Entry* e = (Entry*)data;
            uint64_t i = n;
            do {
                e->~Entry();
                ++e;
                --i;
            } while (i != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_dtor

// @f4 0x1407b39b0
namespace ns_BSTObjectArena_dtor_BGSDistantTreeBlock {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_BGSDistantTreeBlock(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_BGSDistantTreeBlock

// @f4 0x1407b3af0
namespace ns_BSTScatterTableBase_dtor_BGSDistantTreeBlock {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_InstanceData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSDistantTreeBlock(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_InstanceData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSDistantTreeBlock

// @f4 0x1407b3bb0
namespace ns_BSTScatterTableBase_dtor_BGSDistantTreeBlock_2 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_TreeGroup(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSDistantTreeBlock_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_TreeGroup(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSDistantTreeBlock_2

// @f4 0x1407b3d10
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_dtor {
extern void* BSResource_EntryDB_BGSBttDB_DBTraits_vftable[];extern void* BSTSingletonSDMBase_pinstanceS_95;
struct Manager;struct Entry{void* field00;void* field08;void* field10;void BSFixedString_dtor();};struct Queue{void BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(Manager**);};struct Member{void BSResource_REntryCache_Clear_BGSDistantTreeBlock();};struct Manager{void BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantTreeBlock();};void BSResource_DAP_Deallocate(void*);
// The shared headers do not yet describe this manager's large embedded layout.
struct Object{void* vtable;void BSResource_IEntryDB_dtor();void BSResource_EntryDB_BGSBttDB_DBTraits_dtor();};
void Object::BSResource_EntryDB_BGSBttDB_DBTraits_dtor(){vtable=BSResource_EntryDB_BGSBttDB_DBTraits_vftable;Manager* manager=reinterpret_cast<Manager*>(reinterpret_cast<char*>(this)+0x100);manager->BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantTreeBlock();{Manager* current=manager;for(size_t count=128;count;--count)reinterpret_cast<Queue*>(reinterpret_cast<char*>(manager)+0x22600)->BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(&current);}BSTSingletonSDMBase_pinstanceS_95=0;Entry* end=reinterpret_cast<Entry*>(reinterpret_cast<char*>(manager)+0x22510);for(int i=1023;i>=0;--i)(--end)->BSFixedString_dtor();reinterpret_cast<Member*>(reinterpret_cast<char*>(manager)+0x80)->BSResource_REntryCache_Clear_BGSDistantTreeBlock();BSResource_DAP_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<char*>(manager)+0x88));BSResource_IEntryDB_dtor();}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_dtor

// @f4 0x1407b3dd0
namespace ns_BSResource_EntryDBBase_dtor_BGSDistantTreeBlock {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x18];
};

extern "C" void BSResource_REntryCache_Clear_BGSDistantTreeBlock(void* object);
extern "C" void BSResource_DAP_Deallocate(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[8];
    void* unknown088;
    uint8_t unknown090[0x1c480];
    BSFixedString strings[0x400];
};

void BSResource_EntryDBBase_dtor_BGSDistantTreeBlock(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        element->~BSFixedString();
    } while (--count >= 0);
    BSResource_REntryCache_Clear_BGSDistantTreeBlock(&object->unknown080);
    BSResource_DAP_Deallocate(object->unknown088);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BGSDistantTreeBlock

// @f4 0x1407b3e80
namespace ns_BSResource_REntryCache_dtor_BGSDistantTreeBlock {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_BGSDistantTreeBlock(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BGSDistantTreeBlock(NiAVObject* object)
{
    BSResource_REntryCache_Clear_BGSDistantTreeBlock(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BGSDistantTreeBlock

// @f4 0x1407b3ea0
namespace ns_BSResource_RHandleType_dtor_BGSDistantTreeBlock {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TES_2(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TES_2(this, apEntry);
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
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_95;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x1407b3ea0
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_95;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSDistantTreeBlock

// @f4 0x1407b3f00
namespace ns_BSResource_Streamer_dtor_BGSDistantTreeBlock {
struct BSFixedString
{
    uint8_t unknown000[0x18];
};

void BSFixedString_dtor(BSFixedString* object);

struct Object
{
    uint8_t unknown000[0x1c410];
    BSFixedString strings[0x400];
};

void BSResource_Streamer_dtor_BGSDistantTreeBlock(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        BSFixedString_dtor(element);
    } while (--count >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BGSDistantTreeBlock

// @f4 0x1407b3f60
namespace ns_BGSDistantTreeBlock_TreeGroup_dtor {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class RefCounted
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    volatile long count;
};

class Array : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void BGSDistantTreeBlock_TreeGroup_dtor() throw();

    RefCounted* object;
    Array array;
};

void Holder::BGSDistantTreeBlock_TreeGroup_dtor() throw()
{
    array.~Array();
    RefCounted* p = object;
    if (p && AtomicDecrement(&p->count) == 0)
        p->DeleteThis();
}
}   // namespace ns_BGSDistantTreeBlock_TreeGroup_dtor

// @f4 0x1407b3fe0
namespace ns_NiPointer_BSMultiStreamInstanceTriShape_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiStreamInstanceTriShape_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSMultiStreamInstanceTriShape_operator_assign

// @f4 0x1407b5020
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantTreeBlock {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantTreeBlock: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantTreeBlock();

    uint64_t       table[0x800];  // 0
    Bucket buckets[4];    // 4000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantTreeBlock()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantTreeBlock

// @f4 0x1407b5060
namespace ns_BSResource_REntryCache_Clear_BGSDistantTreeBlock {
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

void BSResource_REntryCache_Clear_BGSDistantTreeBlock(Cache* apThis)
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
}   // namespace ns_BSResource_REntryCache_Clear_BGSDistantTreeBlock

// @f4 0x1407b5120
namespace ns_BSTObjectArena_ClearFront_BGSDistantTreeBlock {
// BSTObjectArena_ClearFront_BGSDistantTreeBlock: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BGSDistantTreeBlock(bool releaseBlock);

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

void SlotPool::BSTObjectArena_ClearFront_BGSDistantTreeBlock(bool releaseBlock)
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
}   // namespace ns_BSTObjectArena_ClearFront_BGSDistantTreeBlock

// @f4 0x1407b5390
namespace ns_BSResource_REntryCache_Create_BGSDistantTreeBlock {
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
HeapObject* BSResource_REntryCache_Create_BGSDistantTreeBlock(void* owner, void* argument)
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
}   // namespace ns_BSResource_REntryCache_Create_BGSDistantTreeBlock

// @f4 0x1407b5410
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSDistantTreeBlock {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSDistantTreeBlock(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSDistantTreeBlock

// @f4 0x1407b5450
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSDistantTreeBlock_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSDistantTreeBlock_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSDistantTreeBlock_2

// @f4 0x1407b54e0
namespace ns_BSTArray_DestructItems_BGSDistantTreeBlock {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class BGSDistantTreeBlock {
public:
    struct TreeType {
        unsigned char treeData[32];
        NiRefObject* resource;

        ~TreeType() {
            NiRefObject* object = resource;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis();
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1407b54e0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_DestructItems_BGSDistantTreeBlock

// @f4 0x1407b5540
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_DoLoadIfSameOrBetter {
void BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock(void *adjusted, void *value, bool flag);

void BSResource_EntryDB_BGSBttDB_DBTraits_DoLoadIfSameOrBetter(void *object, void *value) {
  BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock(static_cast<char *>(object) + 0x100, value, true);
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_DoLoadIfSameOrBetter

// @f4 0x1407b5550
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BGSDistantTreeBlock(void*);

void BSResource_EntryDB_BGSBttDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BGSDistantTreeBlock(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x1407b5660
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSDistantTreeBlock {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_BGSDistantTreeBlock(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_lambda_91b0d3ee((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSDistantTreeBlock

// @f4 0x1407b5680
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(void* target, void** pptr);

struct _1407b5680_Inner {
    uint8_t arr[0x22600];
    uint64_t target;
};

struct _1407b5680_Obj {
    uint8_t pad00[0x100];
    _1407b5680_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(_1407b5680_Obj* self, bool all) {
    if (all) {
        _1407b5680_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(&p->target, &ptr);
        }
    } else {
        _1407b5680_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(&p->target, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_FlushReleases_bool

// @f4 0x1407b5700
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_FlushReleases_void {
void BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(void* arg, void* local);

void BSResource_EntryDB_BGSBttDB_DBTraits_FlushReleases(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    BSResource_EntryBucketQueue_Process_lambda_91b0d3ee(p, &local);
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_FlushReleases_void

// @f4 0x1407b5750
namespace ns_BSTScatterTableKernel_GetAt_BGSDistantTreeBlock_2 {
// One 0x18-byte entry of the table's bucket chains.  src: reasoned name
struct HashEntry {
    uint32_t key;       // 0x00
    uint32_t pad;       // 0x04
    uint64_t value;     // 0x08
    HashEntry* next;    // 0x10
};

// The table the lookup walks.  src: reasoned name
struct HashTable {
    uint32_t unknown00;   // 0x00
    uint32_t bucketCount; // 0x04
    uint64_t unknown08;   // 0x08
    HashEntry* chainEnd;  // 0x10
};

// Finds the entry with the key inside the bucket the hash selects.  src: reasoned name
HashEntry* HashTable_Find(HashTable* table, HashEntry* data, uint32_t hash, const uint32_t* lookupKey)
{
    HashEntry* result = 0;
    if (data != 0) {
        HashEntry* entry = &data[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t key = *lookupKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->chainEnd);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSDistantTreeBlock_2

// @f4 0x1407b57b0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSDistantTreeBlock_TreeGroup {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_u_int_BGSDistantTreeBlock_TreeGroup(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSDistantTreeBlock_TreeGroup

// @f4 0x1407b5840
namespace ns_BSResource_EntryDBBase_GetEntry_BGSDistantTreeBlock {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BGSDistantTreeBlock(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_BGSDistantTreeBlock();
extern void* BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BGSDistantTreeBlock(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire_BGSDistantTreeBlock(&owner->table, key, BSResource_REntryCache_NoOpFunctor_BGSDistantTreeBlock);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd(&owner->table, key, &pointer);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BGSDistantTreeBlock

// @f4 0x1407b5910
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock

// @f4 0x1407b5970
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock_2

// @f4 0x1407b5a80
namespace ns_BSTSingletonSDM_InitSDM_BGSDistantTreeBlock {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_95;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_16;
Singleton* BSResource_EntryDB_BGSBttDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSDistantTreeBlock()
{
    if (!BSTSingletonSDMBase_pinstanceS_95)
        BSTSingletonSDMBase_pinstanceS_95 = BSResource_EntryDB_BGSBttDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_16);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSDistantTreeBlock

// @f4 0x1407b5ab0
namespace ns_BSTSingletonSDMBase_InitSDM_BGSDistantTreeBlock {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_95;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_16;
Singleton* BSResource_EntryDB_BGSBttDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSDistantTreeBlock()
{
    if (!BSTSingletonSDMBase_pinstanceS_95)
        BSTSingletonSDMBase_pinstanceS_95 = BSResource_EntryDB_BGSBttDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_16);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSDistantTreeBlock

// @f4 0x1407b5b20
namespace ns_BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock {
class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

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
            BGSDistantTreeBlock*,
            BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBttDB::DBTraits> >,
    1024> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_15;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_15);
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

// src: PC_PDB_2019 0x1407b5b20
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
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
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
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock

// @f4 0x1407b5d30
namespace ns_BSTSingletonSDM_KillSDM_BGSDistantTreeBlock {
// BSResource::EntryDB<BGSBttDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBttDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBttDB_DBTraits();
};

extern BSResource_EntryDBBGSBttDB_DBTraits* BSTSingletonSDMBase_pinstanceS_95_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBttDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBttDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBttDB_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_95_global) {
        BSTSingletonSDMBase_pinstanceS_95_global->~BSResource_EntryDBBGSBttDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_95_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSDistantTreeBlock

// @f4 0x1407b5d60
namespace ns_BSTSingletonSDMBase_KillSDM_BGSDistantTreeBlock {
// BSResource::EntryDB<BGSBttDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBttDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBttDB_DBTraits();
};

extern BSResource_EntryDBBGSBttDB_DBTraits* BSTSingletonSDMBase_pinstanceS_95_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBttDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBttDB::DBTraits>>>>
struct BSResource_EntryDBBGSBttDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBttDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_95_global) {
        BSTSingletonSDMBase_pinstanceS_95_global->~BSResource_EntryDBBGSBttDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_95_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSDistantTreeBlock

// @f4 0x1407b5f30
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock {
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock

// @f4 0x1407b5ff0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_InstanceData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_InstanceData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_InstanceData

// @f4 0x1407b6000
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_TreeGroup {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_TreeGroup()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_TreeGroup

// @f4 0x1407b6010
namespace ns_BSResource_REntryCache_NoOpFunctor_BGSDistantTreeBlock {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_BGSDistantTreeBlock()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_BGSDistantTreeBlock

// @f4 0x1407b6020
namespace ns_BSTObjectArena_PageEnd_BGSDistantTreeBlock {
void* BSTObjectArena_PageEnd_BGSDistantTreeBlock(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_BGSDistantTreeBlock

// @f4 0x1407b6030
namespace ns_BSTObjectArena_PageEndT_BGSDistantTreeBlock {
void* BSTObjectArena_PageEndT_BGSDistantTreeBlock(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEndT_BGSDistantTreeBlock

// @f4 0x1407b6040
namespace ns_BSResource_EntryQueue_Pop_BGSDistantTreeBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_BGSDistantTreeBlock(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_BGSDistantTreeBlock

// @f4 0x1407b62a0
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock {
struct ResourceEntry;
struct ResourceStream;

struct StreamReference
{
    ResourceStream* stream;

    void BSFixedString_ctor_void();
    void BSFixedString_dtor();
};

struct ResourceScan
{
    ResourceEntry* cursor;
    uint32_t index;
    StreamReference stream;

    void Initialize()
    {
        cursor = 0;
        index = 0;
        stream.BSFixedString_ctor_void();
    }

    void Release() { stream.BSFixedString_dtor(); }
};

struct ResourceIndex
{
    ResourceEntry* BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantTreeBlock(uint32_t key, ResourceScan& scan);
};

struct ResourceManager
{
    ResourceIndex& Index()
    {
        return *reinterpret_cast<ResourceIndex*>(reinterpret_cast<char*>(this) + 0x100);
    }

    bool BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantTreeBlock(ResourceEntry* entry, ResourceScan& scan, bool option);
    bool BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock(uint32_t key, bool option);
};

bool ResourceManager::BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock(uint32_t key, bool option)
{
    ResourceScan scan;
    scan.Initialize();

    ResourceEntry* entry = Index().BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantTreeBlock(key, scan);
    bool found = entry ? true : false;
    if (found)
    {
        if (!BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantTreeBlock(entry, scan, option))
        {
            while ((entry = Index().BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantTreeBlock(key, scan)) != 0)
            {
                if (BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantTreeBlock(entry, scan, option))
                    break;
            }
        }
    }

    scan.Release();
    return found;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock

// @f4 0x1407b6580
namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x22490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** freeList) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock

// @f4 0x1407b69a0
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSDistantTreeBlock {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString {
    const char* pData;
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    BSFixedString str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_BSFixedString(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_BGSDistantTreeBlock(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantTreeBlock(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407b69a0
uint32_t EntryDBBase::QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apPath);

    CArgs local;
    local.f0 = arArgs.f0;
    local.f8 = arArgs.f8;
    BSFixedString_ctor_BSFixedString(&local.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request_BGSDistantTreeBlock(kStreamer, apEntry, auiPriority, &local)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantTreeBlock(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantTreeBlock(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSDistantTreeBlock

// @f4 0x1407b6ab0
namespace ns_BSTScatterTableBase_Rehash_BGSDistantTreeBlock {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_3(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSDistantTreeBlock();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSDistantTreeBlock() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSDistantTreeBlock

// @f4 0x1407b6bc0
namespace ns_BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_4(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2

// @f4 0x1407b6cd0
namespace ns_BSResource_EntryDBBase_Release_BGSDistantTreeBlock {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, ...> >::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_TES_2(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x22600];
    EntryBucketQueue ReleaseQueue;      // +0x22600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    BSResource_EntryQueue_Push_TES_2(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_BGSDistantTreeBlock

// @f4 0x1407b6d40
namespace ns_BSResource_RHandleType_Release_BGSDistantTreeBlock {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TES_2(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TES_2(this, apEntry);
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
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_95;

// src: PC_PDB_2019 0x1407b6d40
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_95;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BGSDistantTreeBlock

// @f4 0x1407b6db0
namespace ns_BSResource_Streamer_ReleaseRequest_BGSDistantTreeBlock {
// addr: 0x1407b6db0
// src: PC_PDB_2019 0x1407b6db0
// src: reasoned

struct Entry;
struct Request;

void BSFixedString_dtor(void* apThis) throw();
void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock(void* apThis, Request* apReq) throw();
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry* apEntry) throw();
void BSResource_EntryQueue_Push_TES_2(void* apThis, Entry* apEntry) throw();

class BSFixedString
{
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
    const char* pData;
};

// database entry creation arguments
struct CArgs
{
    uint64_t uiA;
    uint64_t uiB;
    BSFixedString kName;
};

struct Request
{
    uint8_t pad00[0x38];
    Entry* pEntry;
};

struct EntryQueue
{
    void* pItems[3];
    void Push(Entry* apEntry) { BSResource_EntryQueue_Push_TES_2(this, apEntry); }
};

struct EntryDB
{
    uint8_t pad00[0x22700];
    EntryQueue kQueues[128];
    volatile uint32_t uiQueueIndex;
    EntryQueue& GetQueue(uint32_t auiOffset)
    {
        uint32_t i = uiQueueIndex + auiOffset; return kQueues[i % 128];
    }
    void Release(Entry* apEntry)
    {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            GetQueue(127).Push(apEntry);
        }
    }
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_95;

// owning reference to a database entry
class RHandle
{
public:
    RHandle(Entry* apEntry) : pEntry(apEntry) {}
    ~RHandle()
    {
        if (pEntry)
        {
            BSTSingletonSDMBase_pinstanceS_95->Release(pEntry);
        }
    }
    Entry* pEntry;
};

struct FreeQueue
{
    void Add(Request* apReq) { BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock(this, apReq); }
};

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pHeader[0x4000];
    Request kRequests[1024];
    uint8_t pad14000[0x4200];
    FreeQueue kFreeQueue;
    uint8_t pad18201[0x41FF];
    CArgs kArgs[1024];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest_BGSDistantTreeBlock(Request* apReq);
};

void Streamer::BSResource_Streamer_ReleaseRequest_BGSDistantTreeBlock(Request* apReq)
{
    RHandle kHandle(apReq->pEntry);
    apReq->pEntry = 0;
    uint32_t uiIndex = (uint32_t)(apReq - kRequests);
    kArgs[uiIndex].~CArgs();
    kFreeQueue.Add(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BGSDistantTreeBlock

// @f4 0x1407b6f50
namespace ns_BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock_2(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* xParent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantTreeBlock_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock

// @f4 0x1407b70f0
namespace ns_BSTObjectArena_RemoveHeadPage_BGSDistantTreeBlock {
// A 0x400-byte block of pooled items followed by the link to the next block.
struct PoolBlock
{
    uint8_t items[0x400];
    PoolBlock* next;  // 0x400
};

// Pool of chained blocks with a list of free blocks for reuse.
struct BlockPool
{
    void* owner;              // 0x00
    PoolBlock* head;          // 0x08
    PoolBlock** tailLink;     // 0x10
    PoolBlock* currentBlock;  // 0x18
    PoolBlock* freeBlocks;    // 0x20
    void* cursor;             // 0x28
    PoolBlock* readBlock;     // 0x30

    void BSTObjectArena_RemoveHeadPage_BGSDistantTreeBlock(bool release);
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

// Removes the first block from the chain, releasing it or keeping it on the free list.
void BlockPool::BSTObjectArena_RemoveHeadPage_BGSDistantTreeBlock(bool release)
{
    PoolBlock* block = head;
    PoolBlock* next = block->next;
    if (block == currentBlock)
    {
        tailLink = &head;
        cursor = 0;
        readBlock = 0;
        currentBlock = 0;
    }
    else
    {
        readBlock = next;
    }
    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }
    else
    {
        block->next = freeBlocks;
        PoolBlock* removed = head;
        head = next;
        freeBlocks = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSDistantTreeBlock

// @f4 0x1407b7170
namespace ns_BSResource_REntryCache_RemoveTombstones_BGSDistantTreeBlock {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BGSDistantTreeBlock(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_13;

struct _1407b7170_Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    _1407b7170_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407b7170_Page {
    _1407b7170_Entry* items[128];
    _1407b7170_Page* next;
};

struct _1407b7170_Iter {
    _1407b7170_Entry** cur;
    _1407b7170_Page* page;

    _1407b7170_Iter(_1407b7170_Entry** c, _1407b7170_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407b7170_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _1407b7170_Alloc {
    uint64_t unk00;
    _1407b7170_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1407b7170_ChunkQueue {
    _1407b7170_Alloc alloc;
    _1407b7170_Page* head;
    _1407b7170_Page** tailNext;
    _1407b7170_Page* tail;
    _1407b7170_Page* freeList;
    _1407b7170_Entry** tailEnd;
    _1407b7170_Entry** headPtr;
    uint32_t count;

    _1407b7170_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407b7170_ChunkQueue() {
        BSTObjectArena_dtor_BGSDistantTreeBlock(this);
    }

    _1407b7170_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407b7170_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407b7170_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1407b7170_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_1407b7170_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407b7170_Entry** EndPtr() const {
        _1407b7170_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407b7170_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407b7170_Iter(EndPtr(), NULL)
            : _1407b7170_Iter(head ? headPtr : NULL, head);
    }

    _1407b7170_Iter End() const {
        return _1407b7170_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        _1407b7170_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407b7170_Entry* const* slot = &buckets[i];
            _1407b7170_Entry* e = *slot;
            if (e && e != (_1407b7170_Entry*)&BSResource_REntryCache_deadbeef_13) {
                _1407b7170_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407b7170_Iter it = queue.Begin();
        _1407b7170_Iter end = queue.End();
        while (it != end) {
            _1407b7170_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407b7170_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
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
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BGSDistantTreeBlock

// @f4 0x1407b73f0
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_Request {
struct Token {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

Token* BSResource_ID_ctor_char(Token* output);
int BSResource_EntryDBBase_Request_BGSDistantTreeBlock(void* inner, void* first, Token* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_BGSBttDB_DBTraits_Request(Owner* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token token;
    int result = BSResource_EntryDBBase_Request_BGSDistantTreeBlock(owner->inner, first, BSResource_ID_ctor_char(&token), second, flag, count, value);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_Request

// @f4 0x1407b7480
namespace ns_BSResource_EntryDBBase_Request_BGSDistantTreeBlock {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_BGSDistantTreeBlock(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BGSDistantTreeBlock(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_BGSDistantTreeBlock();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BGSDistantTreeBlock(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire_BGSDistantTreeBlock(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor_BGSDistantTreeBlock);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_BSResource_ID_lambda_18b081fd(container->sub_80, key, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(slot, 0);
    return BSResource_EntryDBBase_RequestEntry_BGSDistantTreeBlock(container, arg, item, slot, number, extra);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSDistantTreeBlock

// @f4 0x1407b7580
namespace ns_BSResource_EntryDBBase_Request_BGSDistantTreeBlock_2 {
struct Tmp
{
    char data[0x10];
};

void* BSResource_ID_ctor_char(Tmp* tmp);

struct Owner
{
    void BSResource_EntryDBBase_Request_BGSDistantTreeBlock(void* a, void* tmp, void* b, bool flag, uint32_t n, void* p);
    void BSResource_EntryDBBase_Request_BGSDistantTreeBlock_2(void* a, void* b, bool flag, uint32_t n, void* p);
};

void Owner::BSResource_EntryDBBase_Request_BGSDistantTreeBlock_2(void* a, void* b, bool flag, uint32_t n, void* p)
{
    Tmp tmp;
    BSResource_EntryDBBase_Request_BGSDistantTreeBlock(a, BSResource_ID_ctor_char(&tmp), b, flag, n, p);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSDistantTreeBlock_2

// @f4 0x1407b76f0
namespace ns_BSResource_EntryDBBase_RequestEntry_BGSDistantTreeBlock {
// BSResource_EntryDBBase_RequestEntry_BGSDistantTreeBlock: looks up an entry and, when a new slot was claimed, fills it in.
// src: reasoned name (callees 0x141b6d750/0x1407b4020/0x1407b69a0).

int32_t BSResource_EntryDBBaseUtil_RequestEntryAction(void* a1, void* a2, int32_t* claimed, uint32_t a4);
void BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(void* a1, void* a2);
int32_t BSResource_EntryDBBase_QueueToStreamer_BGSDistantTreeBlock(void* a1, void* a2, void* a3, uint32_t a4, void* a5);

int32_t BSResource_EntryDBBase_RequestEntry_BGSDistantTreeBlock(void* a1, void* a2, void* a3, void* a4, uint32_t a5, void* a6)
{
    int32_t claimed = 0;
    int32_t result = BSResource_EntryDBBaseUtil_RequestEntryAction(a1, a3, &claimed, a5);
    BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(a4, a3);
    if (claimed == 1)
        return BSResource_EntryDBBase_QueueToStreamer_BGSDistantTreeBlock(a1, a2, a3, a5, a6);
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BGSDistantTreeBlock

// @f4 0x1407b7780
namespace ns_BSResource_Streamer_Reschedule_BGSDistantTreeBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 1024, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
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
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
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
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_15;
extern StreamRequest* BSTIntrusiveRBTree_Search_BGSDistantTreeBlock(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][24];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_15);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSBttDB entry database forwards its load-priority merge to
// this streamer.
void BSResource_Streamer_Reschedule_BGSDistantTreeBlock(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BGSDistantTreeBlock(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(queue, &discard.head);
}

} // namespace BttStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BGSDistantTreeBlock

// @f4 0x1407b7b70
namespace ns_BSTObjectArena_Reserve_BGSDistantTreeBlock {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_BGSDistantTreeBlock(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSDistantTreeBlock

// @f4 0x1407b7c00
namespace ns_BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_15;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x22488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_15);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock

// @f4 0x1407b7c90
namespace ns_BSResource_Streamer_ScheduleRequestList_BGSDistantTreeBlock {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_15;
extern "C" void BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x22488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x22488)
void SpliceListToTree(Owner* owner, TreeNode** listHead) {
    TreeNode* node = *listHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_15);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_BGSDistantTreeBlock(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BGSDistantTreeBlock

// @f4 0x1407b7d50
namespace ns_BSTIntrusiveRBTree_Search_BGSDistantTreeBlock {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_15;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_BGSDistantTreeBlock(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_15);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_15);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_BGSDistantTreeBlock

// @f4 0x1407b7e80
namespace ns_BSResource_REntryCache_Search_BGSDistantTreeBlock {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_BGSDistantTreeBlock(HashTable* table, const HashKey* key, HashKey* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_BGSDistantTreeBlock

// @f4 0x1407b7f40
namespace ns_BSTArray_SetAllocSize_BGSDistantTreeBlock {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSDistantTreeBlock_InstanceDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BGSDistantTreeBlock::InstanceData) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSDistantTreeBlock

// @f4 0x1407b7fa0
namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_3 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_3

// @f4 0x1407b80f0
namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_4 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSDistantTreeBlock_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_4

// @f4 0x1407b8240
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSDistantTreeBlock_InstanceData {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSDistantTreeBlock(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BGSDistantTreeBlock_InstanceData(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSDistantTreeBlock(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSDistantTreeBlock(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSDistantTreeBlock_InstanceData

// @f4 0x1407b82d0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSDistantTreeBlock_TreeGroup {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BGSDistantTreeBlock_TreeGroup(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSDistantTreeBlock_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSDistantTreeBlock_2(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSDistantTreeBlock_TreeGroup

// @f4 0x1407b8570
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSDistantTreeBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSDistantTreeBlock(LockVal* lockVal, uint32_t* spinCount) {
    LockVal desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSDistantTreeBlock

// @f4 0x1407b8630
namespace ns_BSResource_Streamer_UnscheduleRequest_BGSDistantTreeBlock {
struct Object;

struct Object
{
	char pad00[0x22490];
	unsigned __int64 u22490;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate_BGSDistantTreeBlock(unsigned __int64);
void BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest_BGSDistantTreeBlock(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u22490)
	{
	unsigned __int64 r0 = BSTIntrusiveRBTree_Iterate_BGSDistantTreeBlock(auiArg1);
	apThis->u22490 = r0;
	}
	BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(auiArg1);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BGSDistantTreeBlock

// @f4 0x1407b86a0
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_UserFlush {
// ?$EntryDB@UDBTraits@BGSBttDB@@@BSResource, virtual function slot 5.
// src: RTTI

int BSResource_EntryDB_BGSBttDB_DBTraits_UserFlush()
{
    return 0;
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_UserFlush

// @f4 0x142a67130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock

// @f4 0x142a67140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2

// @f4 0x142a67150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3

// @f4 0x142a67160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4

// @f4 0x142a67170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5

// @f4 0x142a67180
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6

// @f4 0x142a67190
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7

// @f4 0x142a671a0
namespace ns_init_BGSDistantTreeBlock_TreeTypes {
extern unsigned char BGSDistantTreeBlock_TreeTypes[];
extern unsigned char BGSDistantTreeBlock_TreeTypes_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSDistantTreeBlock_TreeTypes();

void init_BGSDistantTreeBlock_TreeTypes()
{
    BSTArrayHeapAllocator_ctor(BGSDistantTreeBlock_TreeTypes);
    BSTArrayBase_ctor(BGSDistantTreeBlock_TreeTypes_iSize);
    atexit_atonexit(atexit_BGSDistantTreeBlock_TreeTypes);
}
}   // namespace ns_init_BGSDistantTreeBlock_TreeTypes

// @f4 0x142a671d0
namespace ns_init_BGSDistantTreeBlock_spAtlasTexture {
void atexit_BGSDistantTreeBlock_spAtlasTexture();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSDistantTreeBlock_spAtlasTexture()
{
    atexit_atonexit(atexit_BGSDistantTreeBlock_spAtlasTexture);
}
}   // namespace ns_init_BGSDistantTreeBlock_spAtlasTexture

// @f4 0x142a671e0
namespace ns_init_BGSDistantTreeBlock_spSharedAlpha {
void atexit_BGSDistantTreeBlock_spSharedAlpha();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSDistantTreeBlock_spSharedAlpha()
{
    atexit_atonexit(atexit_BGSDistantTreeBlock_spSharedAlpha);
}
}   // namespace ns_init_BGSDistantTreeBlock_spSharedAlpha

// @f4 0x142a671f0
namespace ns_init_BGSBttDB_BttID {
extern unsigned char BGSBttDB_BttID[];
void BSResource_ID_ctor_char(void*, const char*);

void init_BGSBttDB_BttID()
{
    BSResource_ID_ctor_char(BGSBttDB_BttID, ".btt");
}
}   // namespace ns_init_BGSBttDB_BttID

// @f4 0x142a67210
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDistantTreeBlock {
extern unsigned char EmptyIdentifierSC_BGSDistantTreeBlock[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDistantTreeBlock()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSDistantTreeBlock, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDistantTreeBlock

// @f4 0x142bbe890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock

// @f4 0x142bbe8a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_2

// @f4 0x142bbe8b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_3

// @f4 0x142bbe8c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_4

// @f4 0x142bbe8d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_5

// @f4 0x142bbe8e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_6

// @f4 0x142bbe8f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_7

// @f4 0x142bbe900
namespace ns_atexit_BGSDistantTreeBlock_TreeTypes {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern Object* BGSDistantTreeBlock_TreeTypes;
extern int BGSDistantTreeBlock_TreeTypes_iSize;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_BGSDistantTreeBlock_TreeTypes()
{
    Object2* value6 = (Object2*)BGSDistantTreeBlock_TreeTypes;
    if (BGSDistantTreeBlock_TreeTypes != 0)
    {
        Object2* value5 = (Object2*)BGSDistantTreeBlock_TreeTypes;
        if (BGSDistantTreeBlock_TreeTypes_iSize != 0)
        {
            int value = BGSDistantTreeBlock_TreeTypes_iSize;
            Object2* cur = (Object2*)&BGSDistantTreeBlock_TreeTypes->m20;
            unsigned __int64 cur2 = (unsigned int)value;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value4 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value4->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value5 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&BGSDistantTreeBlock_TreeTypes);
        BGSDistantTreeBlock_TreeTypes_iSize = 0;
        value6 = value5;
    }
    BSTArrayBase_dtor(&BGSDistantTreeBlock_TreeTypes_iSize);
    BSTArrayHeapAllocator_dtor(&BGSDistantTreeBlock_TreeTypes);
}
}   // namespace ns_atexit_BGSDistantTreeBlock_TreeTypes

// @f4 0x142bbe980
namespace ns_atexit_BGSDistantTreeBlock_spAtlasTexture {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BGSDistantTreeBlock_spAtlasTexture;

void atexit_BGSDistantTreeBlock_spAtlasTexture()
{
    RefObject* object = BGSDistantTreeBlock_spAtlasTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSDistantTreeBlock_spAtlasTexture

// @f4 0x142bbe9a0
namespace ns_atexit_BGSDistantTreeBlock_spSharedAlpha {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BGSDistantTreeBlock_spSharedAlpha;

void atexit_BGSDistantTreeBlock_spSharedAlpha()
{
    RefObject* object = BGSDistantTreeBlock_spSharedAlpha;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSDistantTreeBlock_spSharedAlpha
