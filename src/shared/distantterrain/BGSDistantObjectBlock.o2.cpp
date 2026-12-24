// Functions of shared/distantterrain/BGSDistantObjectBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>

// @f4 0x1407ab010
namespace ns_BSResource_REntryCache_dtor_BGSDistantObjectBlock {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_BGSDistantObjectBlock(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BGSDistantObjectBlock(NiAVObject* object)
{
    BSResource_REntryCache_Clear_BGSDistantObjectBlock(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BGSDistantObjectBlock

// @f4 0x1407ab030
namespace ns_BSResource_RHandleType_dtor_BGSDistantObjectBlock {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TES(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TES(this, apEntry);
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
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_94;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x1407ab030
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_94;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSDistantObjectBlock

// @f4 0x1407ab090
namespace ns_BSResource_Streamer_dtor_BGSDistantObjectBlock {
// The engine's immutable string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

// One cached entry: three released pointers and a name.  src: reasoned name
struct CacheEntry {
    char pad00[0x10];
    void* first;          // +0x10
    void* second;         // +0x18
    void* third;          // +0x20
    BSFixedString name;   // +0x28
};

// The owner of the entry cache.  src: reasoned name
struct CacheOwner {
    char pad00[0xe400];
    CacheEntry entries[0x200];   // +0xe400
};

extern "C" void BGSBtoDB_DBTraits_ArgsType_dtor(CacheEntry* entry);

// Releases the cached entries, newest first.
void BSResource_Streamer_dtor_BGSDistantObjectBlock(CacheOwner* self)
{
    CacheEntry* entry = self->entries + 0x200;
    int32_t index = 0x1ff;
    do {
        --entry;
        entry->name.~BSFixedString();
        BGSBtoDB_DBTraits_ArgsType_dtor(entry);
    } while (--index >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BGSDistantObjectBlock

// @f4 0x1407ab1c0
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSDistantObjectBlock {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void BGSBtoDB_DBTraits_ArgsType_dtor(Object* obj);

void BSResource_EntryDBTraits_CArgs_dtor_BGSDistantObjectBlock(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    BGSBtoDB_DBTraits_ArgsType_dtor(obj);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSDistantObjectBlock

// @f4 0x1407ab230
namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock {
// src: PC_PDB_2019 0x1407ab230

class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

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
    typedef Entry<BGSDistantObjectBlock*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[5216];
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

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_94;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtoDB::DBTraits>
>& RHandleType<
    Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtoDB::DBTraits>
>::operator=(Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBtoDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_94;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock

// @f4 0x1407ab2b0
namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2 {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_23;

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);               // ReleaseEntryAction
extern void BSResource_EntryQueue_Push_ModelLoader_5(void* bucket, void* entry); // EntryQueue::Push

// A handle holds one pointer to its resource entry.
struct TextureHandle {
    void* pEntry;
};

// A 24-byte release-queue bucket.
struct ReleaseBucket {
    char data[24];
};

// The texture entry database singleton.  // src: PDB 1.10.155
struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

// BSResource::RHandleType<...>::operator=  // src: PDB 1.10.155
TextureHandle* BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(TextureHandle* self, TextureHandle* rhs)
{
    void* pEntry = rhs->pEntry;
    void* oldEntry = self->pEntry;
    if (pEntry != oldEntry)
    {
        rhs->pEntry = nullptr;
        self->pEntry = pEntry;
        if (oldEntry != nullptr)
        {
            EntryDbSingleton* db = (EntryDbSingleton*)BSTSingletonSDMBase_pinstanceS_23;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(oldEntry))
            {
                unsigned int uiIndex = db->uiStep + 63;
                uiIndex &= 0x3F;
                ReleaseBucket* bucket = &db->buckets[uiIndex];
                BSResource_EntryQueue_Push_ModelLoader_5(bucket, oldEntry);
            }
        }
    }
    return self;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2

// @f4 0x1407ab340
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSDistantObjectBlock {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Member18_Arg1
{
	char data[0x8];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
	Member28_Arg1 k28;
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	Member18_Object k18;
	Member20_Object k20;
	Member28_Object k28;
};

void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);

Object* BSResource_EntryDBTraits_CArgs_operator_assign_BGSDistantObjectBlock(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(&apThis->k10, &apArg1->k10);
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(&apThis->k18, &apArg1->k18);
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(&apThis->k20, &apArg1->k20);
	BSFixedString_operator_assign_BSFixedString(&apThis->k28, &apArg1->k28);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSDistantObjectBlock

// @f4 0x1407ab530
namespace ns_BGSBtoDB_DisableBlockVisibilityFunctor_operator_call {
class Thing;

struct Node
{
    char pad000[0x128];
    Thing** children;     // 0x128
    char pad130[4];
    uint16_t count;                 // 0x134
};

class Thing
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual Node* GetNode();                  // 0x20
    virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c();
    virtual Thing* Next();                    // 0x68
    virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a();
    virtual Thing* Resolve();                 // 0x1d8

    char pad08[0x3d - 8];
    uint8_t flag;                   // 0x3d
};

struct Holder
{
    char pad00[8];
    Node* node;           // 0x08
};

struct Owner
{
    char pad00[0x20];
    Holder* holder;       // 0x20
};

int BGSBtoDB_DisableBlockVisibilityFunctor_operator_call(void* a, void* b, Owner** ctx)
{
    for (uint32_t i = 0; i < (*ctx)->holder->node->count; ++i)
    {
        Holder* holder = (*ctx)->holder;
        Thing* w = i < holder->node->count ? holder->node->children[i]->GetNode()->children[0]->Next() : 0;
        Thing* v = w->Next();
        if (v)
            v->Resolve()->flag = 0;
    }
    return 1;
}
}   // namespace ns_BGSBtoDB_DisableBlockVisibilityFunctor_operator_call

// @f4 0x1407ab5f0
namespace ns_BGSBtoDB_EnableBlockVisibilityFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;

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
    uint8_t pad0[0x8];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x128];
    void* m128;
    uint8_t pad130[0x4];
    uint16_t m134;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object6* vf4(Object3*, void*);
};

struct Object6
{
    uint8_t pad0[0x128];
    Object7* m128;
};

struct Object7
{
    Object8* m0;
};

struct Object8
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual Object9* vf13();
};

struct Object9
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual Object10* vf13();
};

struct Object10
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual Object11* vf59();
};

struct Object11
{
    uint8_t pad0[0x3d];
    uint8_t m3d;
};

unsigned int BGSBtoDB_EnableBlockVisibilityFunctor_operator_call(void* apArg1, void* apArg2, Object* apArg3)
{
    uint32_t cur = 0;
    if (0 < apArg3->m0->m20->m8->m134)
    {
        Object3* cur2 = apArg3->m0->m20;
        do
        {
            Object9* value9;
            if (cur < cur2->m8->m134)
            {
                Object5* sub = (Object5*)(((void**)cur2->m8->m128)[cur]);
                Object6* result = sub->vf4(cur2, cur2->m8);
                value9 = (Object9*)result->m128->m0->vf13();
            }
            else
            {
                value9 = 0;
            }
            Object10* result3 = value9->vf13();
            if (result3 != 0)
            {
                Object11* result4 = result3->vf59();
                result4->m3d = 1;
            }
            ++cur;
            cur2 = apArg3->m0->m20;
        } while (cur < cur2->m8->m134);
    }
    return 1;
}
}   // namespace ns_BGSBtoDB_EnableBlockVisibilityFunctor_operator_call

// @f4 0x1407ab6b0
namespace ns_BGSBtoDB_OutputModelInfoFunctor_operator_call {
struct NodeObj {
    virtual ~NodeObj() {}
    virtual void DeleteThis() {}
    uint32_t refCount;      // +8
    uint32_t pad0c;
    uint8_t nameData[0x5c]; // +0x10
    float weight;           // +0x6c
};

struct NodeSlot {
    uint8_t pad[8];
    NodeObj* node;
};

struct SlotOwner {
    uint8_t pad[0x20];
    NodeSlot* slot;
};

struct Reporter {
    void* sink;             // +0
    char text[0x184];       // +8
    uint32_t limit;         // +0x18c
};

extern "C" const char string_485[];
extern "C" const char string_484[];
extern const char* BSFixedString_QString(void* nameData);
extern void NiBinaryStream_PutS(void* sink, void* text);
extern int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

int BGSBtoDB_OutputModelInfoFunctor_operator_call(Reporter* self, void* unused, SlotOwner** src)
{
    NodeObj* node = (*src)->slot->node;
    if (node) _InterlockedIncrement((long*)&node->refCount);
    if (node->refCount > self->limit) {
        const char* name = BSFixedString_QString(node->nameData);
        FormatTextBuffer(self->text, 0x184, string_485, node->refCount, name ? name : string_484, (double)node->weight);
        if (self->sink) NiBinaryStream_PutS(self->sink, self->text);
    }
    uint32_t n = _InterlockedDecrement((long*)&node->refCount);
    if (n == 0) node->DeleteThis();
    return 1;
}
}   // namespace ns_BGSBtoDB_OutputModelInfoFunctor_operator_call

// @f4 0x1407ab770
namespace ns_BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call {
struct Geometry;
struct GeometryData {
    uint8_t unk00[0x10];
    uint32_t flags;
};
struct GeometryRuntime {
    uint8_t unk00[0x18];
    GeometryData* data;
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual Geometry* GetAsGeometry();
};

struct GeometryObject {
    uint8_t unk000[0x140];
    GeometryRuntime* runtime;
};

struct ChildNode {
    uint8_t unk000[0x128];
    NiAVObject** children;
    uint8_t unk130[4];
    uint16_t childCount;
};

struct ModelEntry {
    void* model;
    ChildNode* node;
};

struct ModelRef {
    uint8_t unk00[0x20];
    ModelEntry* entry;
};

struct Renderer;
extern Renderer* BSShaderManager_St;
bool BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(void* model);
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode_NiPoint3_BSCullingProcess(Renderer* renderer, Geometry* geometry, void* params, void* context);

struct ModelVisitor {
    uint32_t BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* unused, ModelRef** ref);

    void* context;
    uint8_t params[8];
};

// Resets and submits every geometry child of the referenced model.
uint32_t ModelVisitor::BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* unused, ModelRef** ref) {
    ModelEntry* entry = (*ref)->entry;
    if (entry) {
        ChildNode* node = entry->node;
        if (BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(entry->model) && node) {
            for (uint32_t i = 0; i < node->childCount; ++i) {
                Geometry* geometry = node->children[i]->GetAsGeometry();
                if (geometry) {
                    reinterpret_cast<GeometryObject*>(geometry)->runtime->data->flags = 0;
                    ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode_NiPoint3_BSCullingProcess(BSShaderManager_St, geometry, params, context);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call

// @f4 0x1407ab850
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor {
struct MemoryManager;
struct BtoResourceDatabase;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSResource_EntryDB_BGSBtoDB_DBTraits_dtor(BtoResourceDatabase* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BtoResourceDatabase
{
    BtoResourceDatabase* BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor(uint32_t deleteFlags);
};

BtoResourceDatabase* BtoResourceDatabase::BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSResource_EntryDB_BGSBtoDB_DBTraits_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor

// @f4 0x1407ab8b0
namespace ns_BGSDistantObjectBlock_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDistantObjectBlock_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDistantObjectBlock_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDistantObjectBlock_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSDistantObjectBlock_scalar_deleting_dtor

// @f4 0x1407ab910
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDistantObjectBlock {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BGSBtoDB_DBTraits_ArgsType_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDistantObjectBlock(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    BGSBtoDB_DBTraits_ArgsType_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDistantObjectBlock

// @f4 0x1407ab9b0
namespace ns_BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock {
struct HandlePointer {
    void* object;
    HandlePointer& BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(HandlePointer& other);
};

struct BSFixedString {
    const char* data;
    BSFixedString& BSFixedString_operator_assign_BSFixedString(const BSFixedString& other);
};

struct PoolEntry {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    HandlePointer unk10;
    HandlePointer unk18;
    HandlePointer unk20;
    BSFixedString unk28;
};

struct PoolNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    PoolNode* next;
};

struct Pool {
    PoolNode* Nodes() { return reinterpret_cast<PoolNode*>(reinterpret_cast<uint8_t*>(this) + 0x2000); }
    PoolEntry* Entries() { return reinterpret_cast<PoolEntry*>(reinterpret_cast<uint8_t*>(this) + 0xE400); }
    PoolNode* BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(PoolNode* node, PoolEntry& out);
};

PoolNode* Pool::BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(PoolNode* node, PoolEntry& out)
{
    PoolNode* next = node->next;
    uint32_t index = static_cast<uint32_t>(node - Nodes());
    PoolEntry& entry = Entries()[index];
    out.unk00 = entry.unk00;
    out.unk08 = entry.unk08;
    out.unk0C = entry.unk0C;
    out.unk10.BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(entry.unk10);
    out.unk18.BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(entry.unk18);
    out.unk20.BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(entry.unk20);
    out.unk28.BSFixedString_operator_assign_BSFixedString(entry.unk28);
    node->next = 0;
    return next;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock

// @f4 0x1407aba60
namespace ns_BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock {
struct _1407aba60_VolInt {
    volatile long v;
    _1407aba60_VolInt() {}
    explicit _1407aba60_VolInt(long x) : v(x) {}
};

static __forceinline long _1407aba60_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407aba60_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock(_1407aba60_Lock* self, void* arg);
}


struct _1407aba60_Lock {
    _1407aba60_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407aba60_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407aba60_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};


void _1407aba60_Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock

// @f4 0x1407abb10
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock {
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

extern Entry BSResource_REntryCache_deadbeef_12;

Entry** BSResource_REntryCache_Search_BGSDistantObjectBlock(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSDistantObjectBlock(a_map, a_key, &BSResource_REntryCache_deadbeef_12);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_12 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock

// @f4 0x1407abb90
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSDistantObjectBlock {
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

void BSResource_REntryCache_AcquireReadCtrl_BGSDistantObjectBlock(Ctrl* apCtrl, BSSafeSleep& arSleep)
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
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSDistantObjectBlock

// @f4 0x1407abc20
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSDistantObjectBlock {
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

void BSResource_REntryCache_AcquireWriteCtrl_BGSDistantObjectBlock(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSDistantObjectBlock

// @f4 0x1407abca0
namespace ns_BSTObjectArena_Add_BGSDistantObjectBlock {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_BGSDistantObjectBlock(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BGSDistantObjectBlock(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_BGSDistantObjectBlock(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSDistantObjectBlock

// @f4 0x1407abcd0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock {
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock(void* item) {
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
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock

// @f4 0x1407abdf0
namespace ns_BSTObjectArena_Begin_BGSDistantObjectBlock {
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
Cursor* BSTObjectArena_Begin_BGSDistantObjectBlock(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BGSDistantObjectBlock

// @f4 0x1407abe60
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSDistantObjectBlock {
// The record whose member at +0x20 is handed on.
struct Recordabe60
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextabe60
{
	void* m_value;  // 00

	~Contextabe60() {}
};

void BGSBtoDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BGSDistantObjectBlock(Contextabe60 a_context, void* a_first, void* a_second, void* a_third, Recordabe60* a_record)
{
	BGSBtoDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSDistantObjectBlock

// @f4 0x1407abea0
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSDistantObjectBlock {
// An 8-byte record passed by value.
struct Extra
{
	void* m_ptr;  // 00
};

void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler
{
	void BSResource_EntryDBBase_CallWaitForEntry_BGSDistantObjectBlock(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler::BSResource_EntryDBBase_CallWaitForEntry_BGSDistantObjectBlock(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(a_target, a_flag, a_value, a_extra);
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSDistantObjectBlock

// @f4 0x1407abed0
namespace ns_BSResource_EntryDBBase_CancelEntry_BGSDistantObjectBlock {
namespace BSResource
{
    struct EntryBase
    {
        char pad00[0x10];
    };

    class EntryDBBaseUtil
    {
    public:
        enum TryFailAction
        {
            TFA_NONE = 0,
            TFA_RELEASE = 1
        };

        static TryFailAction TryFailEntryAction(EntryBase* apEntry);

        char pad00[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;
        E* pTail;
        uint32_t uiCount;
    };

    template <class E, int N>
    class EntryBucketQueue
    {
    public:
        void PushPrevious(E* apEntry)
        {
            uint32_t uiBucket = uiCurrentBucket + N - 1;
            uiBucket %= N;
            Buckets[uiBucket].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };
}

class BGSDistantObjectBlock;

struct BGSBtoDB
{
    struct DBTraits
    {
        char pad00[0x70];
    };
};

namespace BSResource
{
    template <class Traits>
    struct EntryDBBase;
}

namespace BSResource
{
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > BtoTraits;
    typedef Entry<BGSDistantObjectBlock*, BtoTraits::CArgs> BtoEntry;

    template <>
    struct EntryDBBase<BtoTraits> : public EntryDBBaseUtil, public BGSBtoDB::DBTraits
    {
        void CancelEntry(BtoEntry* apEntry);

        char pad80[0x14580];                            // 0x080 ECache, EStreamer
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;   // 0x14600
    };
}

// src: PC_PDB_2019 0x1407abed0
void BSResource::EntryDBBase<BSResource::BtoTraits>::CancelEntry(BtoEntry* apEntry)
{
    if (TryFailEntryAction(apEntry) == TFA_RELEASE)
        ReleaseQueue.PushPrevious(apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BGSDistantObjectBlock

// @f4 0x1407abf20
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantObjectBlock(void*);

void BSResource_EntryDB_BGSBtoDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantObjectBlock(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_CancelLoads

// @f4 0x1407abf30
namespace ns_BSTObjectArena_Clear_BGSDistantObjectBlock {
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
void BSTObjectArena_Clear_BGSDistantObjectBlock(ObjectArena* arena, bool release)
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
}   // namespace ns_BSTObjectArena_Clear_BGSDistantObjectBlock
