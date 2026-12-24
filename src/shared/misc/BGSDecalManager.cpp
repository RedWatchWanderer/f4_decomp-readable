// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x140180530
namespace ns_lambda_3917b636_operator_call_BGSDecalManager {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSDecalManager(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSDecalManager

// @f4 0x140180580
namespace ns_lambda_4b841932_operator_call_BGSDecalManager {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSDecalManager(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSDecalManager

// @f4 0x1401805f0
namespace ns_lambda_b4f61d57_operator_call_BGSDecalManager {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_BGSDecalManager(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_BGSDecalManager

// @f4 0x140180650
namespace ns_lambda_8070c6ed_operator_call_BGSDecalManager {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_operator_call_BGSDecalManager(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_BGSDecalManager

// @f4 0x140180690
namespace ns_BGSDecalManager_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern __declspec(thread) uint32_t etMemContextS_2;
extern const void* BSTCommonStaticMessageQueue_vftable[];

// The lock-free ring behind the static message queue.
struct PendingDecalRing;
PendingDecalRing* BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(void* ring);

struct DecalArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>  src: RTTI
struct PendingSkinnedDecalQueue {
    const void* const* vtable;
    __declspec(align(128)) uint8_t storage[0x2000];
    PendingDecalRing* ring;

    void Construct() {
        vtable = BSTCommonStaticMessageQueue_vftable;
        ring = storage ? (BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(storage), reinterpret_cast<PendingDecalRing*>(storage)) : 0;
    }
};

struct DecalSlots {
    uint32_t slots[63];
};

// The decal manager singleton; its constructor registers the instance first.  src: RTTI
struct BGSDecalManager {
    uint8_t singleton;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    PendingSkinnedDecalQueue pendingSkinnedDecals;
    DecalArray unk2180;
    DecalArray unk2198;
    uint32_t unk21B0;
    DecalArray unk21B8;
    uint32_t unk21D0;
    DecalArray unk21D8;
    DecalSlots unk21F0;

    BGSDecalManager* BGSDecalManager_ctor();
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_48;

BGSDecalManager* BGSDecalManager::BGSDecalManager_ctor() {
    BSTSingletonSDMBase_pinstanceS_48 = this;
    unk04 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    pendingSkinnedDecals.Construct();
    unk2180.Construct();
    unk2198.Construct();
    unk21B0 = 0;
    unk21B8.Construct();
    unk21D0 = 0;
    unk21D8.Construct();
    uint32_t savedContext = etMemContextS_2;
    memset(&unk21F0, 0, sizeof(unk21F0));
    etMemContextS_2 = savedContext;
    return this;
}
}   // namespace ns_BGSDecalManager_ctor

// @f4 0x1401807a0
namespace ns_BGSDecalManager_dtor {
extern const void* const BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_48;

void BGSDecalManager_RemoveAllDecals_bool(void* object, int mode);
void BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter(void* array, void* local);
void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor(void* component);
void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor(void* component);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct MessageQueue
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct DecalManager
{
    uint8_t unk000[0x80];
    const void* const* vtable;
    uint8_t unk088[0x2078];
    void* unk2100;
    uint8_t unk2108[0x78];
    MessageQueue queue;
    uint8_t unk21a8[0x10];
    uint8_t unk21b8[0x10];
    uint8_t unk21c8[0x10];
};

void BGSDecalManager_dtor(DecalManager* manager)
{
    BGSDecalManager_RemoveAllDecals_bool(manager, 0);

    MessageQueue* queue = (MessageQueue*)((uint8_t*)manager + 0x2180);
    uint32_t local;
    BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter(queue, &local);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor((uint8_t*)manager + 0x21d8);
    BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor((uint8_t*)manager + 0x21b8);
    BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor((uint8_t*)manager + 0x2198);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    BSTArrayBase_dtor(&queue->base);
    BSTArrayHeapAllocator_dtor(queue);

    manager->unk2100 = 0;
    manager->vtable = BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;
    BSTSingletonSDMBase_pinstanceS_48 = 0;
}
}   // namespace ns_BGSDecalManager_dtor

// @f4 0x140180a10
namespace ns_BGSDecalManager_AddDecalEmitter {
struct BGSDecalEmitter;

struct BGSDecalManager {
    uint8_t pad00[0x2180];
    BSTArrayHeapAllocator DecalEmitterA_allocator;
    BSTArrayBase DecalEmitterA_base;
    uint8_t pad21a8[0x18];

    void AddDecalEmitter(BGSDecalEmitter* apEmitter);
};

extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, void* functor, uint32_t capacity, uint32_t elemSize);

// src: PC_PDB_2019 0x140180a10
void BGSDecalManager::AddDecalEmitter(BGSDecalEmitter* apEmitter)
{
    if (!apEmitter)
        return;

    BGSDecalManager* manager = this;
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable));
    functor[1] = &manager->DecalEmitterA_allocator;

    BSTArrayHeapAllocator* allocator = &manager->DecalEmitterA_allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(allocator) + 0x10), functor, allocator->capacity, 8);
    if (index != 0xFFFFFFFF) {
        BGSDecalEmitter** slot = reinterpret_cast<BGSDecalEmitter**>(allocator->data) + index;
        if (slot)
            *slot = apEmitter;
    }
}
}   // namespace ns_BGSDecalManager_AddDecalEmitter

// @f4 0x1401817b0
namespace ns_BGSDecalManager_InitializeSkinnedDecal_DECAL_CREATION_DATA {
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class BSRenderPass;
class BSTempEffect;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

template <class T, class C>
class NiTFlags
{
public:
    T Flags;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTNewInterface;

template <class T, class A>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFadeNode : public NiNode
{
};

class NiProperty : public NiObjectNET
{
};

class NiShadeProperty : public NiProperty
{
};

class BSShaderProperty : public NiShadeProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList;
    };

    BSFadeNode* GetFadeNode() const { return pFadeNode; }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
};

class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* GetShaderProperty() const
    {
        return static_cast<BSShaderProperty*>(static_cast<NiProperty*>(spProperties[1]));
    }

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class BSTriShape : public BSGeometry
{
};

class BGSDecalNode : public NiNode
{
public:
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int& ruiCreationTime);
    void FadeSkinnedDecalAtIndex(unsigned int uiIndex);

    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;
    bool bSkinnedNode;
};

class DECAL_CREATION_DATA
{
public:
    NiMatrix3 kProjection;
    NiPoint3A pOrigin;
    NiPoint3A pDirection;
    NiPoint3A pSurfaceNormal;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjRefr;
    NiPointer<NiAVObject> spAVObj;
};

// BGSDecalNode::ms_RTTI (no map entry).
extern "C" const NiRTTI BGSDecalNode_ms_RTTI;
// BGSDecalManager::iMaxSkinDecalPerActor (map entry is not a valid C++ spelling).
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecalPerActor;

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData);
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData, BGSDecalNode* apDecalNode, BSTriShape* apShape);
};

// src: PC_PDB_2019 0x1401817b0
void BGSDecalManager::InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData)
{
    BSTriShape* pShape = arDecalData.spAVObj->IsTriShape();
    BSShaderProperty* pShaderProp = pShape ? pShape->GetShaderProperty() : 0;
    // Q14: inline GetFadeNode() in the ternary preserves the unthreaded null check before the FindBGSDecalNode guard.
    NiNode* pRoot = pShaderProp ? pShaderProp->GetFadeNode() : 0;
    BGSDecalNode* pDecalNode = 0;
    if (pRoot)
        pDecalNode = FindBGSDecalNode(pRoot, true);
    if (!pDecalNode)
        pDecalNode = CreateDecalNode(pRoot, true);

    if (pDecalNode->m_kChildren.GetEffectiveSize() >= BGSDecalManager_iMaxSkinDecalPerActor.uValue.u)
    {
        unsigned int creationTime;
        pDecalNode->FadeSkinnedDecalAtIndex(pDecalNode->GetOldestSkinnedDecalCreationFrameIndex(creationTime));
    }

    const uint32_t uiPreviousContext = etMemContextS_2;
    etMemContextS_2 = 0x21;
    InitializeSkinnedDecal(arDecalData, pDecalNode, pShape);
    etMemContextS_2 = uiPreviousContext;
}

// @f4-second-body 0x140181a30
BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* pDecalNode = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.GetSize(); ++i)
        {
            if (pDecalNode)
                break;
            NiAVObject* pChild = apRoot->m_kChildren.GetAt(i);
            if (pChild && pChild->GetRTTI() == &BGSDecalNode_ms_RTTI)
            {
                pDecalNode = static_cast<BGSDecalNode*>(pChild);
                if ((abSkinnedNode && !pDecalNode->bSkinnedNode) || (!abSkinnedNode && pDecalNode->bSkinnedNode))
                    pDecalNode = 0;
            }
        }
    }
    return pDecalNode;
}
}   // namespace ns_BGSDecalManager_InitializeSkinnedDecal_DECAL_CREATION_DATA

// @f4 0x1401819f0
namespace ns_BGSDecalManager_UpdateDecals {
struct Table
{
    char data[0x20];
};

struct Object
{
    char pad00[4];
    uint32_t first;                 // 0x04
    uint32_t second;                // 0x08
    char pad0c[0x2180 - 0x0c];
    Table table;          // 0x2180
};

void BSTArray_ConditionalRemove_lambda_71b4343a_bool(Table* table, Object** out, bool flag) throw();
void BGSDecalManager_UpdateDecalNodeA(Object* self) throw();

inline void Reset(Object* self)
{
    self->first = 0;
    self->second = 0;
    Object* result;
    BSTArray_ConditionalRemove_lambda_71b4343a_bool(&self->table, &result, true);
}

void BGSDecalManager_UpdateDecals(Object* self)
{
    Reset(self);
    BGSDecalManager_UpdateDecalNodeA(self);
}
}   // namespace ns_BGSDecalManager_UpdateDecals

// @f4 0x140181a30
namespace ns_BGSDecalManager_FindBGSDecalNode {
// src: PC_PDB_2019 0x140181a30
extern "C" const char BGSDecalNode_ms_RTTI[];

class NiAVObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual const void* GetRTTI() const;
};

class BGSDecalNode : public NiAVObject {
public:
    char pad[0x168];
    bool bSkinnedNode;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
    void* _vptr;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short _pad16;
};

class NiNode : public NiAVObject {
public:
    char pad[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BGSDecalManager {
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* result = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.m_usESize && !result; ++i)
        {
            BGSDecalNode* node = (BGSDecalNode*)apRoot->m_kChildren.m_pBase[i].m_pObject;
            if (node && node->GetRTTI() == &BGSDecalNode_ms_RTTI)
            {
                result = node;
                if ((abSkinnedNode && !node->bSkinnedNode) || (!abSkinnedNode && node->bSkinnedNode))
                    result = 0;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSDecalManager_FindBGSDecalNode

// @f4 0x140181b10
namespace ns_BGSDecalManager_CreateDecalNode {
class NiNode;
class BSTempEffect;
class BGSDecalEmitter;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);
extern "C" void* MemoryManager_Allocate(char* buffer, size_t size, unsigned int alignment, bool zeroInit);
class BGSDecalNode;
extern "C" BGSDecalNode* BGSDecalNode_ctor(void* memory, NiNode* apRoot, bool abSkinnedNode);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* array, void* allocatorFunctor, unsigned int capacity, unsigned int elementSize);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class BGSDecalNode : public NiRefObject
{
public:
    BGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

class BGSDecalManager
{
public:
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    bool singletonInitialized;
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    __declspec(align(128)) uint8_t PendingSkinnedDecalAttachQueue[8448];
    uint8_t DecalEmitterA[24];
    uint8_t DecalNodeA[24];
};

// src: PC_PDB_2019 0x140181b10
BGSDecalNode* BGSDecalManager::CreateDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 384, 16, true);
    BGSDecalNode* node;
    if (memory)
    {
        node = BGSDecalNode_ctor(memory, apRoot, abSkinnedNode);
        if (node)
            node->IncRefCount();
    }
    else
    {
        node = nullptr;
    }

    uint8_t* array = (uint8_t*)&DecalNodeA;
    void* allocatorFunctor[2];
    allocatorFunctor[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    allocatorFunctor[1] = array;
    unsigned int index = BSTArrayBase_AddUninitialized(array + 0x10, allocatorFunctor, *(uint32_t*)(array + 8), 8);
    BGSDecalNode** slot = (BGSDecalNode**)(*(uint8_t**)array + (size_t)index * 8);
    if (slot)
    {
        *slot = node;
        if (node)
            node->IncRefCount();
        *slot = node;
    }
    if (node)
        node->DecRefCount();

    return node;
}
}   // namespace ns_BGSDecalManager_CreateDecalNode

// @f4 0x140181c00
namespace ns_BGSDecalManager_RemoveDecal_u_int_bool {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRemoveDecal(void*);

void BGSDecalManager_RemoveDecal_u_int_bool()
{
    TaskQueueInterface_QueueRemoveDecal(TaskQueueInterface_pInstance);
}
}   // namespace ns_BGSDecalManager_RemoveDecal_u_int_bool

// @f4 0x140181c20
namespace ns_BGSDecalManager_RemoveStaticDecalsIntersecting {
struct Reference;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, Reference* reference);
void* TESObjectREFR_GetMultiBound(uint32_t* handle);

struct Reference
{
    virtual void unk00(), unk08(), unk10(), unk18(), unk20(), unk28(), unk30(), unk38();
    virtual void unk40(), unk48(), unk50(), unk58(), unk60(), unk68(), unk70(), unk78();
    virtual void unk80(), unk88(), unk90(), unk98(), unka0(), unka8(), unkb0(), unkb8();
    virtual void unkc0(), unkc8(), unkd0(), unkd8(), unke0(), unke8(), unkf0(), unkf8();
    virtual void unk100(), unk108(), unk110(), unk118(), unk120(), unk128(), unk130(), unk138();
    virtual void unk140(), unk148(), unk150(), unk158(), unk160(), unk168(), unk170(), unk178();
    virtual void unk180(), unk188(), unk190(), unk198(), unk1a0(), unk1a8(), unk1b0(), unk1b8();
    virtual void unk1c0(), unk1c8(), unk1d0(), unk1d8(), unk1e0(), unk1e8(), unk1f0(), unk1f8();
    virtual void unk200(), unk208(), unk210(), unk218(), unk220(), unk228(), unk230(), unk238();
    virtual void unk240(), unk248(), unk250(), unk258(), unk260(), unk268(), unk270(), unk278();
    virtual void unk280(), unk288(), unk290(), unk298(), unk2a0(), unk2a8(), unk2b0(), unk2b8();
    virtual void unk2c0(), unk2c8(), unk2d0(), unk2d8(), unk2e0(), unk2e8(), unk2f0(), unk2f8();
    virtual void unk300(), unk308(), unk310(), unk318(), unk320(), unk328(), unk330(), unk338();
    virtual void unk340(), unk348(), unk350(), unk358(), unk360(), unk368(), unk370(), unk378();
    virtual void unk380(), unk388(), unk390(), unk398(), unk3a0(), unk3a8(), unk3b0(), unk3b8();
    virtual void unk3c0(), unk3c8(), unk3d0(), unk3d8(), unk3e0(), unk3e8(), unk3f0(), unk3f8();
    virtual void unk400(), unk408(), unk410(), unk418(), unk420(), unk428(), unk430(), unk438();
    virtual void unk440(), unk448(), unk450(), unk458();
    virtual void* unk460();
    uint8_t padding[0x20];
    uint32_t handleBits;
};

struct Holder
{
    Reference* reference;
};

struct Owner
{
    uint8_t unk00[0x21b8];
    void* unk21b8;
};

struct HandlePair
{
    void* first;
    void* second;
};

void BSTArray_ConditionalRemove_lambda_b048149b_bool(void* component, HandlePair* pair, bool flag);

void BGSDecalManager_RemoveStaticDecalsIntersecting(Owner* owner, Holder* holder)
{
    Reference* ref = holder->reference;
    uint32_t handle;
    if (ref != 0 && (ref->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);

    HandlePair pair;
    pair.first = TESObjectREFR_GetMultiBound(&handle);
    pair.second = holder->reference->unk460();

    BSTArray_ConditionalRemove_lambda_b048149b_bool(&owner->unk21b8, &pair, true);
}
}   // namespace ns_BGSDecalManager_RemoveStaticDecalsIntersecting

// @f4 0x140181ca0
namespace ns_BGSDecalManager_RemoveAllDecals_bool {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

extern "C" void BSTArray_ConditionalRemove_RemoveTempDecalNodeFunctor_bool(__int64, __int64, unsigned char);
extern "C" void BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter(__int64, __int64);
extern "C" void BGSDecalManager_RemoveAllDecals_void();
extern "C" void BGSDecalManager_RemoveAllPermanentDecals(__int64);
extern "C" void BSTArrayHeapAllocator_Deallocate(__int64);
extern "C" __int64 BSFadeNode_FindParentFadeNode(__int64);
extern "C" bool BSFadeNode_UpdateGeomArray(void*, unsigned int);
extern "C" void* memset(void*, int, size_t);

void BGSDecalManager_RemoveAllDecals_bool(__int64 a0, unsigned char a1)
{
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    __int64 v1039;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1062;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1103;
    __int64 v1104;
    __int64 v1119;
    unsigned int v1120;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1137;
    __int64 v1153;
    __int64 v1154;
    __int64 v1168;
    __int64 v1182;
    unsigned int v1183;
    {
      unsigned int v1184;
      char v_lh1;
      char v_lh0;
      __int64 t11;
      int t13;
      __int64 t20;
      int t22;
      __int64 t29;
      int t31;
      v1007 = (unsigned int)((unsigned int)0);
      v1008 = (unsigned int)((unsigned char)(a1));
      v1009 = (__int64)((__int64)(a0));
      *(__int64*)((char*)((__int64)(a0)) + 4) = (__int64)(v1007);
      *(__int64*)((char*)((__int64)(a0)) + 12) = (__int64)(v1007);
      BGSDecalManager_RemoveAllDecals_void();
      if ((unsigned char)(v1008) != (unsigned char)0) {
          v1023 = (__int64)(v1009 + (__int64)8600);
          v1024 = (__int64)((__int64)&v_lh1);
          v1025 = (unsigned char)((unsigned char)1);
          BSTArray_ConditionalRemove_RemoveTempDecalNodeFunctor_bool((__int64)(v1023), (__int64)(v1024), (unsigned char)(v1025));
      } else {
          v1039 = (__int64)(v1009);
          BGSDecalManager_RemoveAllPermanentDecals((__int64)(v1039));
          v1053 = (unsigned int)((unsigned int)(v1007));
          if ((unsigned int)*(int*)((char*)(v1009) + 8616) > (unsigned int)(v1007)) {
              do {
                  v1054 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
                  v1055 = (unsigned int)(v1053);
                  v1056 = (__int64)(*(__int64*)((char*)(v1054) + (v1055)*8));
                  if (v1056 != (__int64)0) {
                      v1057 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                      if (v1057 != (__int64)0) {
                          v1062 = (__int64)BSFadeNode_FindParentFadeNode((__int64)(v1057));
                          v1071 = (__int64)(v1062);
                          if (v1062 != (__int64)0) {
                              t11 = (__int64)((__int64)&*(int*)((char*)(v1062) + 8));
                              t13 = (int)_InterlockedIncrement((long*)(t11));
                          }
                          v1072 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                          v1073 = (__int64)(v1056);
                          v1074 = (__int64)(*(__int64*)((char*)(v1072)));
                          ((vc0*)(v1072))->s61((__int64)(v1073));
                          if (v1071 != (__int64)0) {
                              *(__int64*)((char*)(v1071) + 264) &= (__int64)(-1073741825);
                              v1088 = (unsigned int)((int)(-1));
                              v1089 = (__int64)(v1071);
                              BSFadeNode_UpdateGeomArray((void*)(v1089), 0xffffffffu);
                              t20 = (__int64)((__int64)&*(int*)((char*)(v1071) + 8));
                              t22 = (int)_InterlockedDecrement((long*)(t20));
                              if (t22 == (int)0) {
                                  v1103 = (__int64)(*(__int64*)((char*)(v1071)));
                                  v1104 = (__int64)(v1071);
                                  ((void (*)(__int64))(*(__int64*)((char*)(v1103) + 8)))((__int64)(v1104));
                              }
                          }
                      }
                  }
                  v1053 = (unsigned int)(v1053 + (unsigned int)1);
              } while (v1053 < (unsigned int)*(int*)((char*)(v1009) + 8616));
          }
          v1119 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
          if (v1119 != (__int64)0) {
              v1120 = (unsigned int)(*(int*)((char*)(v1009) + 8616));
              if (v1120 != (unsigned int)0) {
                  v1121 = (unsigned int)(v1120);
                  do {
                      v1122 = (__int64)(*(__int64*)((char*)(v1119)));
                      if (v1122 != (__int64)0) {
                          t29 = (__int64)((__int64)&*(int*)((char*)(v1122) + 8));
                          t31 = (int)_InterlockedDecrement((long*)(t29));
                          if (t31 == (int)0) {
                              v1123 = (__int64)(*(__int64*)((char*)(v1122)));
                              ((vc1*)(v1122))->s1();
                          }
                      }
                      v1119 = (__int64)(v1119 + (__int64)8);
                      v1121 = (__int64)(v1121 - (__int64)1);
                  } while (v1121 != (__int64)0);
              }
              v1137 = (__int64)(v1009 + (__int64)8600);
              BSTArrayHeapAllocator_Deallocate((__int64)(v1137));
              *(int*)((char*)(v1009) + 8616) = (int)((unsigned int)(v1007));
          }
      }
      v1153 = (__int64)((__int64)&v_lh0);
      v1154 = (__int64)(v1009 + (__int64)8576);
      BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter((__int64)(v1154), (__int64)(v1153));
      if ((__int64)*(__int64*)((char*)(v1009) + 8576) != v1007) {
          v1168 = (__int64)(v1009 + (__int64)8576);
          BSTArrayHeapAllocator_Deallocate((__int64)(v1168));
          *(int*)((char*)(v1009) + 8592) = (int)((unsigned int)(v1007));
      }
      v1182 = (__int64)(v1009 + (__int64)8688);
      v1183 = (unsigned int)((unsigned int)0);
      v1184 = (unsigned int)((int)252);
    }
    memset((void*)(v1009 + 8688), 0, 0xfc);
}
}   // namespace ns_BGSDecalManager_RemoveAllDecals_bool

// @f4 0x140181e20
namespace ns_BGSDecalManager_RemoveAllDecalsFrom3D {
class BGSDecalNode;

class NiNode
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* GetObjectOwner();         // slot 6

    char pad08[0x20];
    NiNode* pParent;                        // 0x28
};

struct Property
{
    char pad00[0x48];
    void* pOwner;                           // 0x48
};

class BSGeometry : public NiNode
{
public:
    char pad30[0x138 - 0x30];
    Property* pSkinProperty;      // 0x138
    void* spSkinInstance;                   // 0x140
};

void BGSDecalNode_RemoveTempDecals(BGSDecalNode* node, const BSGeometry* apGeom);

class BGSDecalManager
{
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apNode, bool abSkinned);
    void RemoveAllDecalsFrom3D(const BSGeometry* apGeom);
};

// src: PC_PDB_2019 0x140181e20
void BGSDecalManager::RemoveAllDecalsFrom3D(const BSGeometry* apGeom)
{
    if (apGeom)
    {
        bool bSkinned = apGeom->spSkinInstance != 0;
        NiNode* pNode;
        if (bSkinned)
        {
            void* pOwner = apGeom->pSkinProperty;
            if (pOwner)
                pOwner = apGeom->pSkinProperty->pOwner;
            pNode = apGeom->pParent;
            while (pNode && pNode->GetObjectOwner() != pOwner)
                pNode = pNode->pParent;
        }
        else
        {
            pNode = apGeom->pParent;
        }
        if (pNode)
        {
            BGSDecalNode* pDecalNode = FindBGSDecalNode(pNode, bSkinned);
            if (pDecalNode)
                BGSDecalNode_RemoveTempDecals(pDecalNode, apGeom);
        }
    }
}
}   // namespace ns_BGSDecalManager_RemoveAllDecalsFrom3D

// @f4 0x140181ee0
namespace ns_BGSDecalManager_RemoveAllDecalsFromCell {
struct Local8;
struct Object;

struct Local8
{
	void* p0;
};

struct Member2180_Object
{
	char data[0x38];
};

struct Member21b8_Object
{
	char data[0x20];
};

struct Member21d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x2180];
	Member2180_Object k2180;
	Member21b8_Object k21b8;
	Member21d8_Object k21d8;
};

void BSTArray_ConditionalRemove_lambda_c8617226_bool(void*, void*, unsigned char);
void BSTArray_ConditionalRemove_lambda_1a4c5243_bool(void*, void*, unsigned char);
void BSTArray_ConditionalRemove_lambda_5b5d2d1a_bool(void*, void*, unsigned char);

void BGSDecalManager_RemoveAllDecalsFromCell(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.p0 = &auiArg1;
	BSTArray_ConditionalRemove_lambda_c8617226_bool(&apThis->k21b8, &kLocal8, 1);
	kLocal8.p0 = &auiArg1;
	BSTArray_ConditionalRemove_lambda_1a4c5243_bool(&apThis->k21d8, &kLocal8, 1);
	kLocal8.p0 = &auiArg1;
	BSTArray_ConditionalRemove_lambda_5b5d2d1a_bool(&apThis->k2180, &kLocal8, 1);
}
}   // namespace ns_BGSDecalManager_RemoveAllDecalsFromCell

// @f4 0x140181f60
namespace ns_BGSDecalManager_FadeOldestSkinnedDecal {
struct Item;

int BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex(Item* item, uint32_t* key);
void BGSDecalNode_FadeSkinnedDecalAtIndex(Item* item, int value);

struct Owner {
    char pad[0x2198];
    Item** data;
    uint32_t capacity;
    uint32_t pad2;
    uint32_t size;

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

void BGSDecalManager_FadeOldestSkinnedDecal(Owner* self) {
    Item* best = 0;
    int bestValue = 0;
    uint32_t bestKey = 0xffffffff;
    Item** it = self->begin();
    Item** last = self->end();
    for (; it != last; ++it) {
        uint32_t key = 0xffffffff;
        int value = BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex(*it, &key);
        if (key < bestKey) {
            best = *it;
            bestKey = key;
            bestValue = value;
        }
    }
    if (best)
        BGSDecalNode_FadeSkinnedDecalAtIndex(best, bestValue);
}
}   // namespace ns_BGSDecalManager_FadeOldestSkinnedDecal

// @f4 0x140182510
namespace ns_BGSDecalManager_IsValidDecalImpact {
struct BGSDecalManager_IsValidDecalImpact_Struct {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
};

extern "C" bool BGSDecalManager_IsValidDecalImpact(BGSDecalManager_IsValidDecalImpact_Struct* self)
{
    uint8_t result = reinterpret_cast<uint8_t (*)(BGSDecalManager_IsValidDecalImpact_Struct*)>(
        *reinterpret_cast<uint64_t*>(self->unk00 + 0x188))(self);
    bool flag = (result == 0);
    if (flag) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unkE0);
        uint32_t value = ptr[0x1A];
        if (value == 0x2D || value == 0x33) {
            flag = false;
        }
    }
    return flag;
}
}   // namespace ns_BGSDecalManager_IsValidDecalImpact

// @f4 0x140182560
namespace ns_BGSDecalManager_GetDecal {
void* BGSDecalManager_GetDecal(void* owner, void** list)
{
    return list[7];
}
}   // namespace ns_BGSDecalManager_GetDecal

// @f4 0x140182570
namespace ns_BGSDecalManager_DoRemoveDecal {
struct Object;

struct Object
{
    virtual void vf0();
    int m8;
    virtual void* vf1();
};

__declspec(noalias) void* BGSDecalManager_RemoveDecal_NiPointer_BSTempEffect_u_int(void*, void*, int);
extern "C" __declspec(noalias) void* BGSDecalManager_RemovePermanentDecal(void*, void*, int);

static __forceinline void Help_1(Object*& tmp)
{
    if (tmp != 0)
    {
        if ((_InterlockedDecrement((long*)&tmp->m8)) == 0)
        {
            tmp->vf1();
        }
    }
}

static __forceinline void Help_2(Object*& tmp)
{
    tmp = 0;
}

void BGSDecalManager_DoRemoveDecal(void* __restrict apArg1, int apArg2, unsigned char apArg3)
{
    union { Object* tmp; unsigned char pad_1[8]; };
    Help_2(tmp);
    if ((uint8_t)apArg3 != 0)
    {
        BGSDecalManager_RemovePermanentDecal(apArg1, &tmp, apArg2);
    }
    else
    {
        BGSDecalManager_RemoveDecal_NiPointer_BSTempEffect_u_int(apArg1, &tmp, apArg2);
    }
    Help_1(tmp);
}
}   // namespace ns_BGSDecalManager_DoRemoveDecal

// @f4 0x1401825f0
namespace ns_BGSDecalManager_InitializeSkinnedDecal_DECAL_CREATION_DATA_BGSDecalNode_BSTriShape {
class BGSDecalManager;
class BSTempEffect;
class BSTriShape;
class MemoryManager;
void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class BGSDecalManager {
    friend void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
private:
    void QueueSkinnedDecal(BSTempEffect *, BSTriShape *);
};
class MemoryManager {
    friend void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern float BGSDecalManager_fDecalLifetime_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t FixedStrings_strSkinnedDecalNode;

uint64_t BSTempEffectGeometryDecal_ctor_DECAL_CREATION_DATA_float_BSTriShape(uint8_t *, uint8_t *, float, uint8_t *);

uint8_t NiObjectNET_SetName_NiObjectNET(uint64_t, uint64_t *);
uint64_t NiNode_ctor(uint8_t *, uint32_t);

inline uint32_t decref_43(int64_t * v2, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    uint8_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint8_t *this_00;
    uint8_t *v4;
    uint8_t *this_01;
    uint64_t v5;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0xd0, 0, false)));
    v5 = 0;
    if (this_00 != (uint8_t *)0x0) {
        v4 = (uint8_t *)BSTempEffectGeometryDecal_ctor_DECAL_CREATION_DATA_float_BSTriShape(this_00,a1,BGSDecalManager_fDecalLifetime_uValue_str,a3);
        if (v4 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 8));
        }
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    if (*(int64_t *)(a1 + 0xa8) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_01 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x140, 0x10, true)));
        if (this_01 != (uint8_t *)0x0) {
            v5 = NiNode_ctor(this_01,0);
        }
        *(uint64_t *)(a1 + 0xa8) = v5;
        NiObjectNET_SetName_NiObjectNET(v5,(uint64_t *)(&FixedStrings_strSkinnedDecalNode));
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)a2 + 0x1d0))(a2,*(uint64_t *)(a1 + 0xa8),true);
    }
    v2 = *(int64_t **)(a1 + 0xa8);
    v3 = *(int64_t **)(v4 + 0x60);
    if (v3 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)(v4 + 0x60) = v2;
        if (v3 != (int64_t *)0x0) {
            v2 = v3 + 1;
            decref_43(v2, v3);
        }
    }
    ((BGSDecalManager *)(self))->QueueSkinnedDecal((BSTempEffect *)(v4), (BSTriShape *)(a3));
    v1 = v4 + 8;
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v4 + 8))(v4);
    }
    return;
}
}   // namespace ns_BGSDecalManager_InitializeSkinnedDecal_DECAL_CREATION_DATA_BGSDecalNode_BSTriShape

// @f4 0x140182760
namespace ns_BGSDecalManager_QueueSkinnedDecal {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject4 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
};
struct VObject5 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64);
};
struct VObject6 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject7 {
    virtual void Unk_00();
    virtual void Unk_01();
};

void BGSDecalManager_QueueSkinnedDecal(__int64 obj, __int64 obj2, __int64 obj3)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int unused;
    } locals;
    __int64 ptr2;
    __int64 value;
    __int64 ptr4;
    unsigned int value2;
    __int64 ptr5;
    __int64 ptr6;
    __int64 value3;
    __int64 ptr8;
    __int64 ptr9;
    __int64 ptr10;
    int value4;
    __int64 ptr11;
    int value5;
    __int64 ptr12;
    int value6;
    __int64 ptr = 0;
    locals.first = ptr;
    locals.second = ptr;
    if (obj2 != 0) {
        ptr8 = (__int64)(int*)((char*)obj2 + 8);
        _InterlockedIncrement((long*)ptr8);
        ptr = locals.second;
        locals.first = obj2;
    }
    if (ptr != obj3) {
        ptr2 = ptr;
        if (obj3 != 0) {
            ptr9 = (__int64)(int*)((char*)obj3 + 8);
            _InterlockedIncrement((long*)ptr9);
        }
        ptr = obj3;
        locals.second = obj3;
        if (ptr2 != 0) {
            ptr10 = (__int64)(int*)((char*)ptr2 + 8);
            value4 = _InterlockedDecrement((long*)ptr10);
            if (value4 == 0) {
                *(__int64*)ptr2;
                ((VObject*)ptr2)->Unk_01();
            }
            ptr = locals.second;
        }
    }
    if (obj2 != 0) {
        if (*(__int64*)((char*)obj2 + 0x60) != 0) {
            if (obj3 != 0) {
                if (*(__int64*)((char*)obj3 + 0x140) != 0) {
                    *(__int64*)obj3;
                    value = ((VObject2*)obj3)->Unk_3B();
                    if (value != 0) {
                        *(__int64*)obj3;
                        ptr4 = ((VObject3*)obj3)->Unk_3B();
                        value2 = *(int*)((char*)obj3 + 0x160);
                        if ((unsigned int)*(int*)((char*)ptr4 + 0x34) <= value2) {
                            ptr5 = locals.first;
                            *(__int64*)ptr5;
                            ((VObject4*)ptr5)->Unk_28();
                            ptr6 = obj + 128;
                            value3 = (__int64)&locals;
                            *(__int64*)ptr6;
                            locals.third = 2;
                            ((VObject5*)ptr6)->Unk_02(value3);
                        }
                    }
                    ptr = locals.second;
                }
            }
        }
    }
    if (ptr != 0) {
        ptr11 = (__int64)(int*)((char*)ptr + 8);
        value5 = _InterlockedDecrement((long*)ptr11);
        if (value5 == 0) {
            *(__int64*)ptr;
            ((VObject6*)ptr)->Unk_01();
        }
    }
    __int64 ptr7 = locals.first;
    if (ptr7 != 0) {
        ptr12 = (__int64)(int*)((char*)ptr7 + 8);
        value6 = _InterlockedDecrement((long*)ptr12);
        if (value6 == 0) {
            *(__int64*)ptr7;
            ((VObject7*)ptr7)->Unk_01();
        }
    }
}
}   // namespace ns_BGSDecalManager_QueueSkinnedDecal

// @f4 0x140182880
namespace ns_BGSDecalManager_UpdateDecalNodeA {
class BGSDecalNode : public NiRefObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* pParent;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }

    void EraseFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiRemaining = this->size - auiIndex - auiCount;
        uint32_t uiMoveCount = (uiRemaining < auiCount) ? uiRemaining : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            (*this)[auiIndex + i].~T();
        this->MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }
};

class BGSDecalManager
{
private:
    void UpdateDecalNodeA();

    uint8_t unk00[0x2198];
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    uint32_t uiDecalNodeARemoveIter;
};

// src: PC_PDB_2019 0x140182880
void BGSDecalManager::UpdateDecalNodeA()
{
    uint32_t uiCount = DecalNodeA.size;
    if (uiCount)
    {
        uint32_t uiIndex = uiDecalNodeARemoveIter;
        uint32_t uiLimit = (uiCount > 16) ? 16 : uiCount;
        uint32_t uiLastIndex = uiCount - 1;
        uint32_t uiIter = 0;
        do
        {
            if (uiIndex > uiLastIndex)
                uiIndex = 0;

            if (!DecalNodeA[uiIndex]->pParent)
            {
                DecalNodeA.EraseFast(uiIndex, 1);
                --uiCount;
                --uiLastIndex;
                if (uiCount < uiLimit)
                    uiLimit = uiCount;
            }
            else
            {
                ++uiIndex;
            }
            ++uiIter;
        } while (uiIter < uiLimit);
        uiDecalNodeARemoveIter = uiIndex;
    }
}
}   // namespace ns_BGSDecalManager_UpdateDecalNodeA

// @f4 0x1401829a0
namespace ns_BGSDecalManager_FindDecal {
// src: PC_PDB_2019 0x1401829a0

struct BSTempEffectD {
    virtual void Unk0();
    virtual void Destroy();
    volatile long refCount;
    uint8_t pad0[0x1c];
    uint32_t effectID;

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&refCount);
        if (newRefCount == 0) Destroy();
    }
};

struct NiPointerD {
    BSTempEffectD* m_pObject;
    NiPointerD& operator=(BSTempEffectD* object) {
        BSTempEffectD* previous = m_pObject;
        if (previous != object) {
            if (object) object->IncRefCount();
            m_pObject = object;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
};

struct ArrayD {
    BSTempEffectD** data;
    uint8_t pad0[8];
    uint32_t count;
    uint8_t pad1[4];
};

struct BGSDecalManagerD {
    uint8_t pad0[0x21b8];
    ArrayD kDecalA;
    uint32_t uiNextDecalWriteIdx;
    uint8_t pad1[4];
    ArrayD kPermanentDecalA;
};

bool FindDecal(BGSDecalManagerD* self, NiPointerD& arTempEffect, unsigned int uiEffectID, bool abPermanent)
{
    ArrayD* arr = abPermanent ? &self->kPermanentDecalA : &self->kDecalA;
    uint32_t i = 0;
    bool found = false;
    for (; i < arr->count && !found; ++i) {
        BSTempEffectD* p = self->kPermanentDecalA.data[i];
        if (p->effectID == uiEffectID) {
            arTempEffect = p;
            found = true;
        }
    }
    return found;
}
}   // namespace ns_BGSDecalManager_FindDecal

// @f4 0x140182a40
namespace ns_BGSDecalManager_RemoveDecal_NiPointer_BSTempEffect_u_int {
class NiRTTI;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long IncRefCount() { return _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectCELL;

// Field names are inferred from construction and update.
class BSTempEffect : public NiObject
{
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

namespace BSDeferredDecal
{
    // Only the field read here has a known place; the rest are not used here.
    class BSDFDecal : public NiRefObject
    {
    public:
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint64_t uiUnknown60;   // meaning unknown
        uint64_t uiUnknown68;   // meaning unknown
        uint64_t uiUnknown70;   // meaning unknown
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
        uint64_t uiUnknown88;   // meaning unknown
        uint64_t uiUnknown90;   // meaning unknown
        uint64_t uiUnknown98;   // meaning unknown
        uint64_t uiUnknownA0;   // meaning unknown
        uint64_t uiUnknownA8;   // meaning unknown
        uint64_t uiUnknownB0;   // meaning unknown
        uint64_t uiUnknownB8;   // meaning unknown
        float fUnknownC0;          // meaning unknown (set to 1.0 by the constructor)
        unsigned short usUnknownC4; // meaning unknown (a constructor argument)
    };
}

extern NiRTTI BSTempEffectScreenSpaceDecal_ms_RTTI;    // BSTempEffectScreenSpaceDecal::ms_RTTI (class in an anonymous namespace)

namespace
{
    class BSTempEffectScreenSpaceDecal : public BSTempEffect
    {
    public:
        bool bUnknown30;                               // meaning unknown
        NiPointer<BSDeferredDecal::BSDFDecal> spDecal;   // name is a guess
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

class BGSDecalEmitter;
class BGSDecalNode;

template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int uiUnknown00;   // meaning unknown
};

class BSTSingletonSDMOpStaticBuffer;

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
};

template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    // Storage the lockless queue object is constructed into (placement new in the manager's constructor).
    __declspec(align(128)) char cQueueBuffer[0x2000];
    void* pQueue;
};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct PendingSkinnedDecal;

private:
    bool RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);

public:
    BSDeferredDecal::BSDFDecal* GetDecal(BSTempEffect* apEffect) const
    {
        return static_cast<BSTempEffectScreenSpaceDecal*>(apEffect)->spDecal;
    }

public:
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;
    BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator> DecalEmitterA;
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    unsigned int uiDecalNodeARemoveIter;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;
    unsigned int uiNextDecalWriteIdx;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;
    unsigned int uiDynamicObjects[63];   // a real array in the class (252 bytes)
};

// src: PC_PDB_2019 0x140182a40
bool BGSDecalManager::RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (uint32_t i = 0; i < kDecalA.size && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            if (pEffect->GetRTTI() == &BSTempEffectScreenSpaceDecal_ms_RTTI)
            {
                unsigned short usIndex = GetDecal(pEffect)->usUnknownC4;
                bool bCounted = GetDecal(pEffect) && usIndex != 0;
                if (bCounted && usIndex > 1)
                {
                    unsigned int uiIndex = (usIndex >> 1) - 1;
                    --uiDynamicObjects[uiIndex];
                }
            }
            arTempEffect = pEffect;
            kDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace ns_BGSDecalManager_RemoveDecal_NiPointer_BSTempEffect_u_int

// @f4 0x140182b50
namespace ns_BGSDecalManager_RemovePermanentDecal {
class TESObjectCELL;

class BSTempEffect : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    float fLifetime;           // 0x10
    TESObjectCELL* pCell;      // 0x18
    float fAge;                // 0x20
    bool bInitialized;         // 0x24
    unsigned int uiEffectID;   // 0x28
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(data)[uiIndex]; }
    uint32_t QSize() const { return size; }
    void Remove(uint32_t uiIndex, uint32_t uiCount);
};

struct PendingSkinnedDecalQueue
{
    char storage[0x2100];
};

class BGSDecalManager
{
public:
    unsigned int uiSingletonFlag;              // 0x0
    unsigned int uiDecalsThisFrame;            // 0x4
    unsigned int uiSkinnedDecalsThisFrame;     // 0x8
    unsigned int uiDecalCount;                 // 0xc
    unsigned int uiSkinnedDecalCount;          // 0x10
    char unk14[0x6c];                          // 0x14
    PendingSkinnedDecalQueue PendingSkinnedDecalAttachQueue;   // 0x80
    BSTArray<void*, BSTArrayHeapAllocator> DecalEmitterA;      // 0x2180
    BSTArray<void*, BSTArrayHeapAllocator> DecalNodeA;         // 0x2198
    unsigned int uiDecalNodeARemoveIter;                       // 0x21b0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;            // 0x21b8
    unsigned int uiNextDecalWriteIdx;                                            // 0x21d0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;   // 0x21d8
    unsigned int uiDynamicObjects[63];                                           // 0x21f0

private:
    bool RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);
};

// src: PC_PDB_2019 0x140182b50
bool BGSDecalManager::RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (unsigned int i = 0; i < kPermanentDecalA.QSize() && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kPermanentDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            arTempEffect = pEffect;
            kPermanentDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace ns_BGSDecalManager_RemovePermanentDecal

// @f4 0x140182c10
namespace ns_BGSDecalManager_UpdateDecalLighting {
// Picks a stencil reference for a dynamic object's decals (reusing the one already on its geometry, or the first
// free slot) and pushes it to every lighting shader in the object's scene graph.

class NiRTTI;
class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
    virtual void Unk18();
    virtual NiNode* IsNode();                // 0x20
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual BSGeometry* IsGeometry();        // 0x40
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;
    unsigned short m_usSize;   // 0x12

    T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x118];
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void UpdateStencilRef(unsigned short ausStencilRef);

    char pad008[0xda];
    unsigned short usStencilRef;   // 0xe2
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;   // BSLightingShaderProperty's RTTI

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x130];
    BSShaderProperty* spShaderProperty;   // 0x138
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

// The two scene-graph visitors (lambdas in the original).
struct FindStencilRef_
{
    unsigned short* pStencilRef;
    unsigned int* puiIndex;
};

struct SetStencilRef_
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BSShaderProperty* pProperty = apGeometry->spShaderProperty;
        bool bLighting = pProperty ? pProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI : false;
        if (bLighting)
        {
            BSLightingShaderProperty* pLighting = static_cast<BSLightingShaderProperty*>(pProperty);
            if (pLighting->usStencilRef != *pStencilRef)
            {
                pLighting->usStencilRef = *pStencilRef;
                pLighting->UpdateStencilRef(*pStencilRef);
            }
        }
        return BSVisit::BSVISIT_CONTINUE;
    }

    unsigned short* pStencilRef;
};

// BSVisit::TraverseScenegraphGeometries for each visitor.
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_25264f67(NiAVObject* apObject, FindStencilRef_& arFunctor);
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(NiAVObject* apObject, SetStencilRef_& arFunctor);

inline BSVisit::BSVisitControl TraverseSetStencilRef_(NiAVObject* apObject, SetStencilRef_& arFunctor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
    if (apObject)
    {
        BSGeometry* pGeometry = apObject->IsGeometry();
        if (pGeometry)
            return arFunctor(pGeometry);
        NiNode* pNode = apObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiCount && eResult != BSVisit::BSVISIT_STOP; ++i)
                eResult = BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(pNode->m_kChildren.GetAt(i), arFunctor);
        }
    }
    return eResult;
}

class BGSDecalManager
{
public:
    void UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef);

    char pad0000[0x21f0];
    unsigned int uiDynamicObjects[63];   // 0x21f0
};

// src: PC_PDB_2019 0x140182c10
void BGSDecalManager::UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef)
{
    arStencilRef = 1;
    unsigned int uiindex = 0xffffffff;
    FindStencilRef_ find = { &arStencilRef, &uiindex };
    BSVisit_TraverseScenegraphGeometries_lambda_25264f67(&arAVObject, find);
    if (uiindex == 0xffffffff)
    {
        for (unsigned int i = 0; i < 63; ++i)
        {
            if (!uiDynamicObjects[i])
            {
                uiindex = i;
                arStencilRef = static_cast<unsigned short>(i * 2 + 3);
                break;
            }
        }
    }
    if (uiindex != 0xffffffff)
        ++uiDynamicObjects[uiindex];

    SetStencilRef_ set = { &arStencilRef };
    TraverseSetStencilRef_(&arAVObject, set);
}
}   // namespace ns_BGSDecalManager_UpdateDecalLighting

// @f4 0x140182d90
namespace ns_BGSDecalEmitter_ctor {
struct BGSDecalEmitter_ctor_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
    void* unk10;
};

extern "C" BGSDecalEmitter_ctor_Struct* BGSDecalEmitter_ctor(BGSDecalEmitter_ctor_Struct* self, void* src_ptr, void* r8_ptr, uint32_t r9_val)
{
    self->unk10 = nullptr;

    if (src_ptr != nullptr)
    {
        _InterlockedIncrement((long*)((uint8_t*)src_ptr + 8));
        self->unk10 = src_ptr;
    }

    self->unk08 = r8_ptr;
    self->unk00 = r9_val;
    self->unk04 = 0;

    return self;
}
}   // namespace ns_BGSDecalEmitter_ctor

// @f4 0x140182dc0
namespace ns_BGSDecalEmitter_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BGSDecalEmitter_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
        const uint32_t atomicValue301 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue301 != 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface_27*>(value131)->Invoke();
        }
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value421 == 0)) {
        const uint32_t atomicValue511 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value));
        if (!(atomicValue511 != 0)) {
            const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value421);
            reinterpret_cast<DispatchInterface_3c*>(value421)->Invoke();
        }
    }
}
}   // namespace ns_BGSDecalEmitter_dtor

// @f4 0x140188010
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBGSDecalNode;  // NiPointer<BGSDecalNode>

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBGSDecalNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BGSDecalNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x140188040
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSTempEffect;  // NiPointer<BSTempEffect>

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTempEffectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSTempEffect>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_MoveItems

// @f4 0x140188070
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager

// @f4 0x140188120
namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Pop {
extern "C" bool BSTCommonStaticMessageQueue_TryPop_BGSDecalManager_PendingSkinnedDecal(void* self, void* message);
// src: PC_PDB_2019 0x140188120
bool BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Pop(void* self, void* message) { return BSTCommonStaticMessageQueue_TryPop_BGSDecalManager_PendingSkinnedDecal(self, message); }
}   // namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Pop

// @f4 0x140188130
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BGSDecalManager_PendingSkinnedDecal {
struct Object;

struct Object
{
    uint8_t pad0[0xc00];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BGSDecalManager_PendingSkinnedDecal(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal(&apArg1->m8);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BGSDecalManager_PendingSkinnedDecal

// @f4 0x140188140
namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Push {
class PendingSkinnedDecalQueue;
extern void BSTCommonStaticMessageQueue_TryPush_BGSDecalManager_PendingSkinnedDecal(PendingSkinnedDecalQueue* queue);

void BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Push(PendingSkinnedDecalQueue* queue)
{
    BSTCommonStaticMessageQueue_TryPush_BGSDecalManager_PendingSkinnedDecal(queue);
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Push

// @f4 0x140188150
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_QAllocSize(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140188160
namespace ns_BSResource_Entry_QData_BGSDecalManager {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSResource_Entry_QData_BGSDecalManager(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_BSResource_Entry_QData_BGSDecalManager

// @f4 0x140188170
namespace ns_BGSDecalNode_QDecalA {
struct Obj { char m_pad[1]; };
Obj* BGSDecalNode_QDecalA(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace ns_BGSDecalNode_QDecalA

// @f4 0x140188180
namespace ns_BSDeferredDecal_BSDFDecal_QDecalDepth {
struct Obj {
    char m_pad_0x0[0xb8];
    float m_value;
};

float BSDeferredDecal_BSDFDecal_QDecalDepth(Obj* self) { return self->m_value; }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QDecalDepth

// @f4 0x140188190
namespace ns_BGSImpactData_QDecalDoNotSubdivide {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool BGSImpactData_QDecalDoNotSubdivide(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSImpactData_QDecalDoNotSubdivide

// @f4 0x1401881a0
namespace ns_BSDeferredDecal_BSDFDecal_QDecalHeight {
struct Obj {
    char m_pad_0x0[0xb4];
    float m_value;
};

float BSDeferredDecal_BSDFDecal_QDecalHeight(Obj* self) { return self->m_value; }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QDecalHeight

// @f4 0x1401881b0
namespace ns_BSTempEffectGeometryDecal_QDecalParent {
struct UnkObject {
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
    void* unk60;
};

void* BSTempEffectGeometryDecal_QDecalParent(UnkObject* self) {
    return self->unk60;
}
}   // namespace ns_BSTempEffectGeometryDecal_QDecalParent

// @f4 0x1401881c0
namespace ns_BSDeferredDecal_BSDFDecal_QDecalWidth {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float BSDeferredDecal_BSDFDecal_QDecalWidth(Obj* self) { return self->m_value; }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QDecalWidth

// @f4 0x1401881d0
namespace ns_BSTempEffectScreenSpaceDecal_QDynamic {
struct TargetStruct
{
    uint8_t unk00[0x38];
    void* unk38;
};

struct SubStruct
{
    uint8_t unk00[0xc4];
    uint16_t unk1c4;
};

extern "C" uint8_t BSTempEffectScreenSpaceDecal_QDynamic(TargetStruct* self)
{
    if (self->unk38 != nullptr)
    {
        if (static_cast<SubStruct*>(self->unk38)->unk1c4 > 0)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_QDynamic

// @f4 0x1401881f0
namespace ns_BSTempEffectScreenSpaceDecal_QDynamicObject {
void *BSTempEffectScreenSpaceDecal_QDynamicObject(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x38);
  return *reinterpret_cast<void *const *>(static_cast<char *>(nested) + 0x60);
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_QDynamicObject

// @f4 0x140188200
namespace ns_BSTempEffect_QEffectID {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int BSTempEffect_QEffectID(Owner* p) { return p->value; }
}   // namespace ns_BSTempEffect_QEffectID

// @f4 0x140188210
namespace ns_BSResource_FileID_QExt {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[4];
    int value;
};

// Reads the value through argument 1.
int BSResource_FileID_QExt(Owner* p) { return p->value; }
}   // namespace ns_BSResource_FileID_QExt

// @f4 0x140188220
namespace ns_BSShaderProperty_QFadeNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* BSShaderProperty_QFadeNode(UnkObject* self) {
    return self->unk48;
}
}   // namespace ns_BSShaderProperty_QFadeNode

// @f4 0x140188230
namespace ns_BSTSingletonSDMBase_QInitialized_BGSDecalManager {
extern void* BSTSingletonSDMBase_pinstanceS_48;

bool BSTSingletonSDMBase_QInitialized_BGSDecalManager()
{
    return BSTSingletonSDMBase_pinstanceS_48 != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_BGSDecalManager

// @f4 0x140188240
namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_48;

void* BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_48;
}
}   // namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140188250
namespace ns_BSTSingletonSDMBase_QInstance_BGSDecalManager {
extern void* BSTSingletonSDMBase_pinstanceS_48;

void* BSTSingletonSDMBase_QInstance_BGSDecalManager()
{
    return BSTSingletonSDMBase_pinstanceS_48;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSDecalManager

// @f4 0x140188260
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSDecalManager {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_48[];

void* BSTSingletonSDMBase_QInstancePtr_BGSDecalManager()
{
    return BSTSingletonSDMBase_pinstanceS_48;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSDecalManager

// @f4 0x140188270
namespace ns_NiTexture_QIsSRGB {
struct Flags
{
	char pad00[0x42];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool NiTexture_QIsSRGB(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_NiTexture_QIsSRGB

// @f4 0x140188280
namespace ns_BSMultiBoundAABB_QMultiBoundRadius {
struct Object {
    uint8_t unknown000[0x30];
    __m128 unknown030;
};

extern __m128 DirectX_g_XMInfinity;

__m128 BSMultiBoundAABB_QMultiBoundRadius(const Object* object)
{
    __m128 source = object->unknown030;
    __m128 squared = _mm_mul_ps(source, source);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    __m128 limit = DirectX_g_XMInfinity;
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0x00));
    __m128 difference = _mm_cmpneq_ps(limit, length);
    return _mm_and_ps(difference, length);
}
}   // namespace ns_BSMultiBoundAABB_QMultiBoundRadius

// @f4 0x1401882b0
namespace ns_DecalData_QMultiplicativeBlending {
// Stand-in for the object this reads; the flags byte is split into named bit fields.
struct FlagByteObject {
    uint8_t field_0[0x1d];
    uint8_t lowNibble : 4;
    uint8_t flagBit4 : 1;
    uint8_t highBits : 3;
};

// Returns bit 4 of the flags byte.
uint8_t DecalData_QMultiplicativeBlending(FlagByteObject* object) {
    return object->flagBit4;
}
}   // namespace ns_DecalData_QMultiplicativeBlending

// @f4 0x1401882c0
namespace ns_BSDeferredDecal_BSDFDecal_QOrigin {
struct Obj { char m_pad[1]; };
Obj* BSDeferredDecal_BSDFDecal_QOrigin(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QOrigin

// @f4 0x1401882d0
namespace ns_BGSDecalEmitter_QParticleData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGSDecalEmitter_QParticleData(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BGSDecalEmitter_QParticleData

// @f4 0x1401882e0
namespace ns_BSDeferredDecal_BSDFDecal_QProjection {
struct UnkObject {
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
    uint8_t unk70;
};

void* BSDeferredDecal_BSDFDecal_QProjection(UnkObject* self) {
    return &self->unk70;
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_QProjection

// @f4 0x1401882f0
namespace ns_BSGeometry_QSkinInstance {
struct Obj {
    char m_pad_0x0[0x140];
    void* m_value;
};

void* BSGeometry_QSkinInstance(Obj* self) { return self->m_value; }
}   // namespace ns_BSGeometry_QSkinInstance

// @f4 0x140188300
namespace ns_FixedStrings_QSkinnedDecalNode {
// src: reasoned name

extern unsigned char FixedStrings_strSkinnedDecalNode[];

void* FixedStrings_QSkinnedDecalNode()
{
    return FixedStrings_strSkinnedDecalNode;
}
}   // namespace ns_FixedStrings_QSkinnedDecalNode

// @f4 0x140188310
namespace ns_BSLightingShaderProperty_QStencilRef {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAtE2(const uint16_t* fields) {
    return fields[113];
}
}   // namespace ns_BSLightingShaderProperty_QStencilRef

// @f4 0x140188320
namespace ns_BSTempEffectScreenSpaceDecal_QStencilRef {
struct Object;
struct Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

struct Type1_38
{
	char pad00[0xc4];
	unsigned short uc4;
};

unsigned int BSTempEffectScreenSpaceDecal_QStencilRef(Object* apThis)
{

	return apThis->p38->uc4;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_QStencilRef

// @f4 0x140188330
namespace ns_BSGeometrySegmentData_QTotalNumPrimitives {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[52];
    int value;
};

// Reads the value through argument 1.
int BSGeometrySegmentData_QTotalNumPrimitives(Owner* p) { return p->value; }
}   // namespace ns_BSGeometrySegmentData_QTotalNumPrimitives

// @f4 0x140188340
namespace ns_BSTriShape_QTriangleCount {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    unsigned int unk160;
};

unsigned int BSTriShape_QTriangleCount(C* self)
{
    return self->unk160;
}
}   // namespace ns_BSTriShape_QTriangleCount

// @f4 0x140188350
namespace ns_NiPointer_BGSDecalNode_Release {
extern "C" long _InterlockedDecrement(long* addend);

class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

void NiPointer_BGSDecalNode_Release(void* context, RefCounted* object)
{
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
}
}   // namespace ns_NiPointer_BGSDecalNode_Release

// @f4 0x140188370
namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_Release {
// NiPointer_BSDeferredDecal_BSDFDecal_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSDeferredDecal_BSDFDecal_Release(Inner* a_object);
};

void Object::NiPointer_BSDeferredDecal_BSDFDecal_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_Release

// @f4 0x140188390
namespace ns_NiPointer_BSTempEffect_Release {
// NiPointer_BSTempEffect_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTempEffect_Release(Inner* a_object);
};

void Object::NiPointer_BSTempEffect_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTempEffect_Release

// @f4 0x1401883b0
namespace ns_NiPointer_BSTempEffectGeometryDecal_Release {
// NiPointer_BSTempEffectGeometryDecal_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTempEffectGeometryDecal_Release(Inner* a_object);
};

void Object::NiPointer_BSTempEffectGeometryDecal_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTempEffectGeometryDecal_Release

// @f4 0x1401883d0
namespace ns_NiPointer_BSTempEffectParticle_Release {
// NiPointer_BSTempEffectParticle_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTempEffectParticle_Release(Inner* a_object);
};

void Object::NiPointer_BSTempEffectParticle_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTempEffectParticle_Release

// @f4 0x1401883f0
namespace ns_NiPointer_BSTriShape_Release {
// NiPointer_BSTriShape_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTriShape_Release(Inner* a_object);
};

void Object::NiPointer_BSTriShape_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTriShape_Release

// @f4 0x140188410
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* data;             // +0x00
    uint32_t unk08;         // Q4 debt
    uint32_t unk0c;         // Q4 debt
    BSTArrayBase f10;       // +0x10 (size at +0x10)

    void BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove(uint32_t p2, uint32_t p3);
};

void Cls::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove(uint32_t p2, uint32_t p3)
{
    if (p3 == f10.size) {
        if (data != 0) {
            f10.size = 0;
        }
    } else {
        f10.MoveItems(data, p2, p2 + p3, f10.size - p2 - p3, 8);
        f10.size -= p3;
    }
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove

// @f4 0x140188470
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Remove {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BGSDecalNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188470
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBGSDecalNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BGSDecalNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BGSDecalNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BGSDecalNode>));
        size -= count;
    }
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Remove

// @f4 0x140188550
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTempEffect : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188550
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTempEffectArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTempEffect>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSTempEffect>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSTempEffect>));
        size -= count;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove

// @f4 0x140188630
namespace ns_BGSDecalManager_RemoveAllDecals_void {
// A reference-counted entry in the teardown list.  src: reasoned name
struct RefObject {
    void** m_vptr;          // 0x00
    volatile long m_iRefs;  // 0x08
};

// The host whose entry list is torn down: the pointer block at +0x21b8 and the
// entry count at +0x21c8.  src: reasoned name
struct Host {
    uint8_t m_pad00[0x21b8];  // 0x0000
    RefObject** m_ppEntries;  // 0x21b8
    uint8_t m_pad20[0x08];    // 0x21c0
    uint32_t m_uiCount;       // 0x21c8
};

// Releases every entry and clears the list.  src: reasoned name
void Host_ClearEntries(Host* self)
{
    RefObject** entries = self->m_ppEntries;
    if (!entries)
        return;

    uint32_t count = self->m_uiCount;
    if (count) {
        size_t remaining = count;
        do {
            RefObject* entry = *entries;
            if (entry) {
                long refs = _InterlockedDecrement(&entry->m_iRefs);
                if (refs == 0)
                    ((void (*)(RefObject*))entry->m_vptr[1])(entry);
            }
            ++entries;
        } while (--remaining);
    }
    self->m_uiCount = 0;
}
}   // namespace ns_BGSDecalManager_RemoveAllDecals_void

// @f4 0x1401886a0
namespace ns_BGSDecalManager_RemoveAllPermanentDecals {
struct BGSDecalManager;
struct Object2;
struct Object3;
struct Object4;

struct BGSDecalManager
{
    uint8_t pad0[0x21d8];
    unsigned char m21d8; // +0x21d8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void BGSDecalManager_RemoveAllPermanentDecals(BGSDecalManager* apThis)
{
    Object2* sub = (Object2*)&apThis->m21d8;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace ns_BGSDecalManager_RemoveAllPermanentDecals

// @f4 0x140188710
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1401887b0
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveAt {
class BGSDecalNode;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1401887b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BGSDecalNode> > BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BGSDecalNode> >);
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140188820
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveAt {
class BSTempEffect;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140188820
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BSTempEffect> > BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BSTempEffect> >);
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140188890
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSDecalEmitter {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSDecalEmitter(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSDecalEmitter(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSDecalEmitter

// @f4 0x140188920
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSDecalEmitterPtrArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSDecalEmitter*));
    size -= count;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x140188980
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_NiPointer_BGSDecalNode {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr {
    ~SmartPtr()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator EraseUnordered(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::EraseUnordered(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_NiPointer_BGSDecalNode

// @f4 0x140188a40
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSDecalNode : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188a40
void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BGSDecalNode> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x140188ae0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_NiPointer_BSTempEffect {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr {
    ~SmartPtr()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_NiPointer_BSTempEffect

// @f4 0x140188ba0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BSTempEffect : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188ba0
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BSTempEffect> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x140188c40
namespace ns_BSTempEffectScreenSpaceDecal_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(BGSSaveGameBuffer *self, class TESForm const *apForm, unsigned int aiUnusuedMetaDataArg);
extern unsigned int NiTexture_QLoadLevel();
extern bool BSGraphics_Renderer_IsTextureCubeMap(void *self, class NiTexture *apTexture);
extern void BGSSaveGameBuffer_SaveData_NiMatrix3_u_int_u_int(BGSSaveGameBuffer *self, class NiMatrix3 const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveData_NiPoint3A_u_int_u_int(BGSSaveGameBuffer *self, class NiPoint3A const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void BSSaveGameAVObject_BGSSaveGameBuffer_NiAVObject_bool_bool_u_int(class BGSSaveGameBuffer *apSaveGameBuffer, class NiAVObject const *apObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal, unsigned int aiUnusuedMetaDataArg);
extern char BSGraphics_gRenderer[];

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char pad08[0x10];
  class TESForm *form;
};
extern void BSTempEffect_SaveGame(BSTempEffect *self, BGSSaveGameBuffer *apSaveGameBuffer);

class NiTexture {
public:
  char pad[0x42];
  unsigned char flags;
};

struct DecalTexture {
  unsigned width, height, depth;
  char pad0c[0x14];
  NiTexture *texture;
};

struct DecalInfo {
  char pad00[0x10];
  DecalTexture *textures[10];
  class NiAVObject *object;
  char pad68[8];
  char matrix[0x30];
  char point[0x10];
  float f0, f1, f2;
  float fbc, fc0;
  unsigned short wc4;
  unsigned char bc6, bc7, bc8, bc9, bca, bcb, bcc;
};

class TESForm {
public:
  char pad[0x44];
  unsigned char formType;
};

namespace {
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
  char pad20[0x10];
  bool flag;
  char pad31[7];
  DecalInfo *info;
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};
}

// src: PC_PDB_2019 0x140188c40
void BSTempEffectScreenSpaceDecal::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTempEffect_SaveGame(this, apSaveGameBuffer);
  BGSSaveGameBuffer_SaveFormID_TESForm_u_int(apSaveGameBuffer, form, 0);
  apSaveGameBuffer->SaveData(&flag, 1);
  for (unsigned i = 0; i < 10; ++i) {
    bool isValidDecal = info->textures[i] && info->textures[i]->texture;
    apSaveGameBuffer->SaveData(&isValidDecal, 1);
    if (isValidDecal) {
      DecalTexture *decal = info->textures[i];
      unsigned w0 = decal->width, h0 = decal->height, d0 = decal->depth;
      unsigned depth = d0, width = w0, height = h0;
      apSaveGameBuffer->SaveData(&depth, 4);
      apSaveGameBuffer->SaveData(&width, 4);
      apSaveGameBuffer->SaveData(&height, 4);
      NiTexture *validTexture = info->textures[i]->texture;
      unsigned loadLevel = NiTexture_QLoadLevel();
      apSaveGameBuffer->SaveData(&loadLevel, 4);
      bool isSRGB = (validTexture->flags >> 1) & 1;
      apSaveGameBuffer->SaveData(&isSRGB, 1);
      bool isCubeMap = BSGraphics_Renderer_IsTextureCubeMap(BSGraphics_gRenderer, validTexture);
      apSaveGameBuffer->SaveData(&isCubeMap, 1);
    }
  }
  bool isValidInfo = info && form && form->formType == 8;
  apSaveGameBuffer->SaveData(&isValidInfo, 1);
  if (isValidInfo) {
    BGSSaveGameBuffer_SaveData_NiMatrix3_u_int_u_int(apSaveGameBuffer, (NiMatrix3 *)info->matrix, 0x30, 0);
    BGSSaveGameBuffer_SaveData_NiPoint3A_u_int_u_int(apSaveGameBuffer, (NiPoint3A *)info->point, 0x10, 0);
    BSSaveGameAVObject_BGSSaveGameBuffer_NiAVObject_bool_bool_u_int(apSaveGameBuffer, info->object, true, true, 0);
    float f0 = info->f0;
    float f1 = info->f1;
    float f2 = info->f2;
    apSaveGameBuffer->SaveData(&f0, 4);
    apSaveGameBuffer->SaveData(&f1, 4);
    apSaveGameBuffer->SaveData(&f2, 4);
    apSaveGameBuffer->SaveData(&info->bc6, 1);
    apSaveGameBuffer->SaveData(&info->wc4, 2);
    apSaveGameBuffer->SaveData(&info->fc0, 4);
    apSaveGameBuffer->SaveData(&info->bc8, 1);
    apSaveGameBuffer->SaveData(&info->bc9, 1);
    apSaveGameBuffer->SaveData(&info->bca, 1);
    apSaveGameBuffer->SaveData(&info->bcb, 1);
    apSaveGameBuffer->SaveData(&info->bcc, 1);
    apSaveGameBuffer->SaveData(&info->fbc, 4);
    apSaveGameBuffer->SaveData(&info->bc7, 1);
  }
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_SaveGame

// @f4 0x1429ad850
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager

// @f4 0x1429ad880
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDecalManager {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDecalManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDecalManager

// @f4 0x1429ad890
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSDecalManager {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSDecalManager

// @f4 0x1429ad8e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager

// @f4 0x1429ad8f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2

// @f4 0x1429ad900
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3

// @f4 0x1429ad910
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4

// @f4 0x1429ad920
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5

// @f4 0x1429ad930
namespace ns_init_BGSDecalManager_bAllowDecalsOnAlpha {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bAllowDecalsOnAlpha;   // INISetting "bAllowDecalsOnAlpha:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bAllowDecalsOnAlpha();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowDecalsOnAlpha:Decals": registers it with the INISettingCollection.
// src: STRING "bAllowDecalsOnAlpha:Decals" (the key of the setting at BGSDecalManager_bAllowDecalsOnAlpha)
void InitINISetting_bAllowDecalsOnAlpha_Decals()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bAllowDecalsOnAlpha);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bAllowDecalsOnAlpha);
}
}   // namespace ns_init_BGSDecalManager_bAllowDecalsOnAlpha

// @f4 0x1429ad990
namespace ns_init_BGSDecalManager_bDecalMultithreaded {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bDecalMultithreaded;   // INISetting "bDecalMultithreaded:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bDecalMultithreaded();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecalMultithreaded:Decals": registers it with the INISettingCollection.
// src: STRING "bDecalMultithreaded:Decals" (the key of the setting at BGSDecalManager_bDecalMultithreaded)
void InitINISetting_bDecalMultithreaded_Decals()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bDecalMultithreaded);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bDecalMultithreaded);
}
}   // namespace ns_init_BGSDecalManager_bDecalMultithreaded

// @f4 0x1429ad9f0
namespace ns_init_BGSDecalManager_bDecals {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bDecals;   // INISetting "bDecals:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bDecals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bDecals:Decals" (the key of the setting at BGSDecalManager_bDecals)
void InitINISetting_bDecals_Decals()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bDecals);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bDecals);
}
}   // namespace ns_init_BGSDecalManager_bDecals

// @f4 0x1429ada50
namespace ns_init_BGSDecalManager_bForceAllDecals {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bForceAllDecals;   // INISetting "bForceAllDecals:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bForceAllDecals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceAllDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bForceAllDecals:Decals" (the key of the setting at BGSDecalManager_bForceAllDecals)
void InitINISetting_bForceAllDecals_Decals()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bForceAllDecals);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bForceAllDecals);
}
}   // namespace ns_init_BGSDecalManager_bForceAllDecals

// @f4 0x1429adab0
namespace ns_init_BGSDecalManager_bSkinnedDecals {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bSkinnedDecals;   // INISetting "bSkinnedDecals:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bSkinnedDecals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSkinnedDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bSkinnedDecals:Decals" (the key of the setting at BGSDecalManager_bSkinnedDecals)
void InitINISetting_bSkinnedDecals_Decals()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bSkinnedDecals);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bSkinnedDecals);
}
}   // namespace ns_init_BGSDecalManager_bSkinnedDecals

// @f4 0x1429adb10
namespace ns_init_BGSDecalManager_fDecalLifetime {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting BGSDecalManager_fDecalLifetime;
void DestroyINISetting_fDecalLifetime_Display();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDecalLifetime:Display"
void InitINISetting_fDecalLifetime_Display()
{
    INISettingCollection::Register(&BGSDecalManager_fDecalLifetime, 30.0f);
    atexit_atonexit(DestroyINISetting_fDecalLifetime_Display);
}
}   // namespace ns_init_BGSDecalManager_fDecalLifetime

// @f4 0x1429adb80
namespace ns_init_BGSDecalManager_iMaxDecals {
struct Setting;

struct INIPrefSettingCollection
{
    virtual ~INIPrefSettingCollection();
    virtual void Register(Setting& setting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern Setting BGSDecalManager_iMaxDecals;
extern __declspec(thread) int32_t etMemContextS_2;

void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_BGSDecalManager_iMaxDecals();
int32_t atexit_atonexit(void (*cleanup)());

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

int32_t init_BGSDecalManager_iMaxDecals()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(BGSDecalManager_iMaxDecals);
    context.Leave();
    return atexit_atonexit(atexit_BGSDecalManager_iMaxDecals);
}
}   // namespace ns_init_BGSDecalManager_iMaxDecals

// @f4 0x1429adbe0
namespace ns_init_BGSDecalManager_iMaxDecalsPerFrame {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting BGSDecalManager_iMaxDecalsPerFrame;   // INIPrefSetting "iMaxDecalsPerFrame:Display"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_BGSDecalManager_iMaxDecalsPerFrame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxDecalsPerFrame:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxDecalsPerFrame:Display" (the key of the setting at BGSDecalManager_iMaxDecalsPerFrame)
void InitINIPrefSetting_iMaxDecalsPerFrame_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&BGSDecalManager_iMaxDecalsPerFrame);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_iMaxDecalsPerFrame);
}
}   // namespace ns_init_BGSDecalManager_iMaxDecalsPerFrame

// @f4 0x1429adc40
namespace ns_init_BGSDecalManager_iMaxSkinDecalPerActor {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_iMaxSkinDecalPerActor;   // INISetting "uMaxSkinDecalPerActor:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_iMaxSkinDecalPerActor();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxSkinDecalPerActor:Decals": registers it with the INISettingCollection.
// src: STRING "uMaxSkinDecalPerActor:Decals" (the key of the setting at BGSDecalManager_iMaxSkinDecalPerActor)
void InitINISetting_uMaxSkinDecalPerActor_Decals()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_iMaxSkinDecalPerActor);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_iMaxSkinDecalPerActor);
}
}   // namespace ns_init_BGSDecalManager_iMaxSkinDecalPerActor

// @f4 0x1429adca0
namespace ns_init_BGSDecalManager_iMaxSkinDecals {
extern __declspec(thread) int32_t etMemContextS_2;
struct RegistryEntry;
extern RegistryEntry BGSDecalManager_iMaxSkinDecals;

struct Registry
{
    virtual void Clear() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};
extern Registry* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void atexit_BGSDecalManager_iMaxSkinDecals();
int atexit_atonexit(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

int init_BGSDecalManager_iMaxSkinDecals()
{
    AllocationContextScope context;
    context.Enter(0x63);
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&BGSDecalManager_iMaxSkinDecals);
    context.Leave();
    return atexit_atonexit(atexit_BGSDecalManager_iMaxSkinDecals);
}
}   // namespace ns_init_BGSDecalManager_iMaxSkinDecals

// @f4 0x1429add00
namespace ns_init_BGSDecalManager_iMaxSkinDecalsPerFrame {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Open();
    virtual void Insert(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS_2;
extern IniSetting BGSDecalManager_iMaxSkinDecalsPerFrame;
extern IniSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_BGSDecalManager_iMaxSkinDecalsPerFrame();
int atexit_atonexit(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

int init_BGSDecalManager_iMaxSkinDecalsPerFrame()
{
    AllocationContextScope allocation;
    allocation.Enter(0x63);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Insert(&BGSDecalManager_iMaxSkinDecalsPerFrame);
    allocation.Leave();
    return atexit_atonexit(atexit_BGSDecalManager_iMaxSkinDecalsPerFrame);
}
}   // namespace ns_init_BGSDecalManager_iMaxSkinDecalsPerFrame

// @f4 0x1429add60
namespace ns_init_BSTempEffectScreenSpaceDecal_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSTempEffectScreenSpaceDecal_ms_RTTI;
extern uint8_t BSTempEffect_ms_RTTI;
}

// src: string BSTempEffectScreenSpaceDecal; registers this Gamebryo type.
void RegisterType_BSTempEffectScreenSpaceDecal()
{
    NiRTTI_ctor(&BSTempEffectScreenSpaceDecal_ms_RTTI, "BSTempEffectScreenSpaceDecal", &BSTempEffect_ms_RTTI);
}
}   // namespace ns_init_BSTempEffectScreenSpaceDecal_ms_RTTI

// @f4 0x1429add80
namespace ns_init_DEG_15_BGSDecalManager {
extern float DEG_1_BGSDecalManager;
extern float DEG_15_BGSDecalManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDecalManager()
{
    DEG_15_BGSDecalManager = DEG_1_BGSDecalManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSDecalManager

// @f4 0x1429adda0
namespace ns_init_DEG_1_BGSDecalManager {
extern float DEG_TO_RAD_BGSDecalManager;
extern float DEG_1_BGSDecalManager;

void init_DEG_1_BGSDecalManager()
{
    DEG_1_BGSDecalManager = DEG_TO_RAD_BGSDecalManager;
}
}   // namespace ns_init_DEG_1_BGSDecalManager

// @f4 0x1429addc0
namespace ns_init_DecalDataLock {
extern unsigned char DecalDataLock[];
extern unsigned char atexit_DecalDataLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_DecalDataLock()
{
    InitializeCriticalSection(&DecalDataLock);
    atexit_atonexit((void (*)())&atexit_DecalDataLock);
}
}   // namespace ns_init_DecalDataLock

// @f4 0x1429addf0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDecalManager {
extern unsigned char EmptyIdentifierSC_BGSDecalManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDecalManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSDecalManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDecalManager

// @f4 0x1429ade00
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDecalManager {
extern float fHk2BSScaleSC_BGSDecalManager;
extern float fBS2HkScaleSC_BGSDecalManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDecalManager()
{
    fBS2HkScaleSC_BGSDecalManager = 1.0f / fHk2BSScaleSC_BGSDecalManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDecalManager

// @f4 0x1429ade20
namespace ns_init_fDecalLODStart {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fDecalLODStart;
void DestroyINISetting_fDecalLOD0_Display();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDecalLOD0:Display"
void InitINISetting_fDecalLOD0_Display()
{
    INISettingCollection::Register(&fDecalLODStart, 800.0f);
    atexit_atonexit(DestroyINISetting_fDecalLOD0_Display);
}
}   // namespace ns_init_fDecalLODStart

// @f4 0x1429ade90
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDecalManager {
extern float DEG_15_BGSDecalManager;
extern float fMaxAngleToConsiderForwardC_BGSDecalManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDecalManager()
{
    fMaxAngleToConsiderForwardC_BGSDecalManager = DEG_15_BGSDecalManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDecalManager

// @f4 0x1429adeb0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDecalManager {
extern float DEG_1_BGSDecalManager;
extern float fSmallAngleS_BGSDecalManager;

void init_Movement_Constants_fSmallAngleS_BGSDecalManager()
{
    fSmallAngleS_BGSDecalManager = DEG_1_BGSDecalManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDecalManager

// @f4 0x1429aded0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDecalManager {
extern float DEG_1_BGSDecalManager;
extern float fSmallAngleSpeedS_BGSDecalManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDecalManager()
{
    fSmallAngleSpeedS_BGSDecalManager = DEG_1_BGSDecalManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDecalManager

// @f4 0x1429ae030
namespace ns_init_sDecalTempEffectFactory {
extern unsigned char sDecalTempEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDecalTempEffectFactory();

void init_sDecalTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(2, sDecalTempEffectFactory);
    atexit_atonexit(atexit_sDecalTempEffectFactory);
}
}   // namespace ns_init_sDecalTempEffectFactory

// @f4 0x1429ae060
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDecalManager {
extern "C" float fBS2HkScaleSC_BGSDecalManager;
extern "C" float vBS2HkScaleSC_BGSDecalManager;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSDecalManager;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSDecalManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSDecalManager()
{
    float v = fBS2HkScaleSC_BGSDecalManager;
    vBS2HkScaleSC_BGSDecalManager = v;
    vBS2HkScaleSC_m128_f32_1_BGSDecalManager = v;
    vBS2HkScaleSC_m128_f32_2_BGSDecalManager = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDecalManager

// @f4 0x1429ae090
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDecalManager {
extern "C" float fHk2BSScaleSC_BGSDecalManager;
extern "C" float vHk2BSScaleSC_BGSDecalManager;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSDecalManager;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSDecalManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSDecalManager()
{
    float v = fHk2BSScaleSC_BGSDecalManager;
    vHk2BSScaleSC_BGSDecalManager = v;
    vHk2BSScaleSC_m128_f32_1_BGSDecalManager = v;
    vHk2BSScaleSC_m128_f32_2_BGSDecalManager = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDecalManager

// @f4 0x142b58940
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager

// @f4 0x142b589a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager

// @f4 0x142b589b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_2

// @f4 0x142b589c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_3

// @f4 0x142b589d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_4

// @f4 0x142b589e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDecalManager_5

// @f4 0x142b589f0
namespace ns_atexit_BGSDecalManager_bAllowDecalsOnAlpha {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAllowDecalsOnAlpha:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bAllowDecalsOnAlpha;

// Exit-time destructor of the INI setting "bAllowDecalsOnAlpha:Decals".  src: STRING "bAllowDecalsOnAlpha:Decals" (the setting's key)
void DestroyINISetting_bAllowDecalsOnAlpha_Decals()
{
    BGSDecalManager_bAllowDecalsOnAlpha.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bAllowDecalsOnAlpha

// @f4 0x142b58a30
namespace ns_atexit_BGSDecalManager_bDecalMultithreaded {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDecalMultithreaded:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bDecalMultithreaded;

// Exit-time destructor of the INI setting "bDecalMultithreaded:Decals".  src: STRING "bDecalMultithreaded:Decals" (the setting's key)
void DestroyINISetting_bDecalMultithreaded_Decals()
{
    BGSDecalManager_bDecalMultithreaded.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bDecalMultithreaded

// @f4 0x142b58a70
namespace ns_atexit_BGSDecalManager_bDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bDecals;

// Exit-time destructor of the INI setting "bDecals:Decals".  src: STRING "bDecals:Decals" (the setting's key)
void DestroyINISetting_bDecals_Decals()
{
    BGSDecalManager_bDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bDecals

// @f4 0x142b58ab0
namespace ns_atexit_BGSDecalManager_bForceAllDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceAllDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bForceAllDecals;

// Exit-time destructor of the INI setting "bForceAllDecals:Decals".  src: STRING "bForceAllDecals:Decals" (the setting's key)
void DestroyINISetting_bForceAllDecals_Decals()
{
    BGSDecalManager_bForceAllDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bForceAllDecals

// @f4 0x142b58af0
namespace ns_atexit_BGSDecalManager_bSkinnedDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bSkinnedDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bSkinnedDecals;

// Exit-time destructor of the INI setting "bSkinnedDecals:Decals".  src: STRING "bSkinnedDecals:Decals" (the setting's key)
void DestroyINISetting_bSkinnedDecals_Decals()
{
    BGSDecalManager_bSkinnedDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bSkinnedDecals

// @f4 0x142b58b30
namespace ns_atexit_BGSDecalManager_fDecalLifetime {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDecalLifetime:Display".
extern SettingT<INISettingCollection> BGSDecalManager_fDecalLifetime;

// Exit-time destructor of the INI setting "fDecalLifetime:Display".  src: STRING "fDecalLifetime:Display" (the setting's key)
void DestroyINISetting_fDecalLifetime_Display()
{
    BGSDecalManager_fDecalLifetime.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_fDecalLifetime

// @f4 0x142b58b70
namespace ns_atexit_BGSDecalManager_iMaxDecals {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "uMaxDecals:Decals" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxDecals;

void SettingDestructor_uMaxDecals_Decals()
{
    BGSDecalManager_iMaxDecals = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&BGSDecalManager_iMaxDecals);

    Setting_dtor(&BGSDecalManager_iMaxDecals);
}
}   // namespace ns_atexit_BGSDecalManager_iMaxDecals

// @f4 0x142b58bb0
namespace ns_atexit_BGSDecalManager_iMaxDecalsPerFrame {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxDecalsPerFrame;

void SettingDestructor_iMaxDecalsPerFrame_Display()
{
    BGSDecalManager_iMaxDecalsPerFrame = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&BGSDecalManager_iMaxDecalsPerFrame);

    Setting_dtor(&BGSDecalManager_iMaxDecalsPerFrame);
}
}   // namespace ns_atexit_BGSDecalManager_iMaxDecalsPerFrame

// @f4 0x142b58bf0
namespace ns_atexit_BGSDecalManager_iMaxSkinDecalPerActor {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxSkinDecalPerActor:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecalPerActor;

// Exit-time destructor of the INI setting "uMaxSkinDecalPerActor:Decals".  src: STRING "uMaxSkinDecalPerActor:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecalPerActor_Decals()
{
    BGSDecalManager_iMaxSkinDecalPerActor.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_iMaxSkinDecalPerActor

// @f4 0x142b58c30
namespace ns_atexit_BGSDecalManager_iMaxSkinDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxSkinDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecals;

// Exit-time destructor of the INI setting "uMaxSkinDecals:Decals".  src: STRING "uMaxSkinDecals:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecals_Decals()
{
    BGSDecalManager_iMaxSkinDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_iMaxSkinDecals

// @f4 0x142b58c70
namespace ns_atexit_BGSDecalManager_iMaxSkinDecalsPerFrame {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxSkinDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxSkinDecalsPerFrame;

void SettingDestructor_iMaxSkinDecalsPerFrame_Display()
{
    BGSDecalManager_iMaxSkinDecalsPerFrame = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&BGSDecalManager_iMaxSkinDecalsPerFrame);

    Setting_dtor(&BGSDecalManager_iMaxSkinDecalsPerFrame);
}
}   // namespace ns_atexit_BGSDecalManager_iMaxSkinDecalsPerFrame

// @f4 0x142b58cb0
namespace ns_atexit_DecalDataLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DecalDataLock;

void atexit_DecalDataLock()
{
    DeleteCriticalSection(&DecalDataLock);
}
}   // namespace ns_atexit_DecalDataLock

// @f4 0x142b58cc0
namespace ns_atexit_fDecalLODStart {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDecalLOD0:Display".
extern SettingT<INISettingCollection> fDecalLODStart;

// Exit-time destructor of the INI setting "fDecalLOD0:Display".  src: STRING "fDecalLOD0:Display" (the setting's key)
void DestroyINISetting_fDecalLOD0_Display()
{
    fDecalLODStart.~SettingT();
}
}   // namespace ns_atexit_fDecalLODStart

// @f4 0x142b58dc0
namespace ns_atexit_sDecalTempEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];
extern void* sDecalTempEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sDecalTempEffectFactory()
{
    sDecalTempEffectFactory = ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable;
    ITempEffectFactory_UnregisterFactory(2);
    sDecalTempEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sDecalTempEffectFactory
