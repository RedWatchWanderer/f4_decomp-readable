// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "NiExtraData.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <cstring>
#include <emmintrin.h>
#include <cstdint>
#include "shared/ArrayCount.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BlockTree.h"
#include "shared/Bucket.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NiTObjectArray.h"
#include "shared/OwnedRef.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefBase.h"
#include "shared/RefCounted.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/TreeBlock.h"
#include "shared/Vector3.h"
#include "shared/NiQuaternion.h"
#include "shared/Visitor.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/FixedString.h"
#include "shared/HandleManager.h"
#include "shared/NoOpFunctor.h"
#include "NiPoint4.h"
#include "shared/ScatterEntry.h"
#include "Setting.h"
#include "shared/BSTArrayIterator.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "NiObjectNET.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/HandleRefObject.h"
#include "BSTArray_inst.h"
#include "shared/OwnedObject.h"
#include "types/BSShaderMaterial.h"
#include "types/ScrapHeap.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/HavokBodySaveLoad.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/BSFadeNode.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BGSBodyPart.h"
#include "types/BGSBodyPartData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiNode.h"
#include "types/DISMEMBERMENT_CREATION_DATA.h"
#include "types/BSTriShape.h"
#include "types/NiAlphaProperty.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "types/BSGeometrySegmentData.h"
#include "layout/BSDismember_DismemberCSData.h"
#include "layout/BSDismember_DismemberOutput.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSTBTreePolicy_BSFixedString_unsigned_int.h"
#include "layout/BSTObjectArena_LIMB_ENUM.h"
#include "layout/NiPointer_BSGeometrySegmentData.h"
#include "layout/NiPointer_BSSubIndexTriShape.h"
#include "layout/hknpBody.h"
#include "layout/hknpCollisionFlags.h"

// @f4 0x1402acc00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismember_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismember_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismember_lambda_3917b636_operator_call

// @f4 0x1402acc50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* pRootLocation;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool BSDismember_lambda_4b841932_operator_call(const void* visitor, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_BSDismember_lambda_4b841932_operator_call

// @f4 0x1402acca0  shared/tempeffects/BSDismember.cpp:183
// Does nothing (an empty override or callback).
void BSDismember_VertexData_dtor()
{
}

// @f4 0x1402ad390  shared/tempeffects/BSDismember.cpp:646
namespace ns_BSDismember_DismemberCSData_ClearBuffers {
// Releases the object's render resources through the renderer: one of kind A (+100), one of kind B (+F0) and six
// of kind C.

struct RenderResources
{
	void BSGraphics_Renderer_DecRef_StructuredBuffer(void* a_resource);  // release kind A
	void BSGraphics_Renderer_ClearBufferUAVSRV_VertexBuffer(void* a_resource);  // release kind B
	void BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(void* a_resource);  // release kind C
};

extern RenderResources BSGraphics_gRenderer;

struct DismemberCSData
{
	void BSDismember_DismemberCSData_ClearBuffers();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t OriginalVertexDesc;  // 0D8
	uint64_t NewVertexDesc;  // 0E0
	uint64_t unk0E8;  // 0E8
	void* pNewVertexBuffer;    // 0F0
	uint64_t unk0F8;    // 0F8
	void* pOutputStructuredBuffer;    // 100
	void* pNewBodyIndexBuffer;   // 108
	uint64_t unk110;    // 110
	void* pNewLimbIndexBuffer;   // 118
	uint64_t unk120;    // 120
	void* pNewStumpIndexBuffer;   // 128
	void* pNewLimbStumpIndexBuffer;   // 130
	void* pNewBodyMeatCuffIndexBuffer;   // 138
	void* pNewLimbMeatCuffIndexBuffer;   // 140
};

void DismemberCSData::BSDismember_DismemberCSData_ClearBuffers()
{
	BSGraphics_gRenderer.BSGraphics_Renderer_DecRef_StructuredBuffer(pOutputStructuredBuffer);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_VertexBuffer(pNewVertexBuffer);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(pNewBodyIndexBuffer);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(pNewLimbIndexBuffer);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(pNewStumpIndexBuffer);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(pNewLimbStumpIndexBuffer);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(pNewBodyMeatCuffIndexBuffer);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(pNewLimbMeatCuffIndexBuffer);
}
}   // namespace ns_BSDismember_DismemberCSData_ClearBuffers

// @f4 0x1402ad440  shared/tempeffects/BSDismember.cpp:658
namespace ns_BSDismember_DismemberCSData_DeleteBuffers {
struct RenderResource;
struct ResourceManager;

extern ResourceManager BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_VertexBuffer(ResourceManager* manager, RenderResource* resource);
void BSGraphics_Renderer_DecRef_IndexBuffer(ResourceManager* manager, RenderResource* resource);

// Owner of a set of render resources registered with the global resource manager.
struct DismemberCSData
{
    uint8_t pad000[0xf0];
    RenderResource* pNewVertexBuffer;    // 0xf0
    uint8_t pad0f8[0x10];
    RenderResource* pNewBodyIndexBuffer;   // 0x108
    uint8_t pad110[8];
    RenderResource* pNewLimbIndexBuffer;   // 0x118
    uint8_t pad120[8];
    RenderResource* pNewStumpIndexBuffer;   // 0x128
    RenderResource* pNewLimbStumpIndexBuffer;   // 0x130
    RenderResource* pNewBodyMeatCuffIndexBuffer;   // 0x138
    RenderResource* pNewLimbMeatCuffIndexBuffer;   // 0x140

    void BSDismember_DismemberCSData_DeleteBuffers();
};

// Hands every resource back to the resource manager.
void DismemberCSData::BSDismember_DismemberCSData_DeleteBuffers()
{
    BSGraphics_Renderer_DecRef_VertexBuffer(&BSGraphics_gRenderer, pNewVertexBuffer);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pNewBodyIndexBuffer);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pNewLimbIndexBuffer);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pNewStumpIndexBuffer);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pNewLimbStumpIndexBuffer);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pNewBodyMeatCuffIndexBuffer);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pNewLimbMeatCuffIndexBuffer);
}
}   // namespace ns_BSDismember_DismemberCSData_DeleteBuffers

// @f4 0x1402ad4e0  shared/tempeffects/BSDismember.cpp:696
namespace ns_BSDismembermentLimbExtraData_ctor {
struct BSDismembermentLimbExtraData;

struct BSDismembermentLimbExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int iValue;
	unsigned int eGeometryType;
};

extern char BSDismembermentLimbExtraData_sTag[];
extern void* BSDismembermentLimbExtraData_vftable[];
void NiExtraData_ctor();
void NiExtraData_SetName(BSDismembermentLimbExtraData*, void*);

BSDismembermentLimbExtraData* BSDismembermentLimbExtraData_ctor(BSDismembermentLimbExtraData* apThis, int aiValue, unsigned int aeGeometryType)
{
	NiExtraData_ctor();
	apThis->pVtable = BSDismembermentLimbExtraData_vftable;
	apThis->iValue = (unsigned int)aiValue;
	apThis->eGeometryType = (unsigned int)aeGeometryType;
	NiExtraData_SetName(apThis, BSDismembermentLimbExtraData_sTag);
	return apThis;
}
}   // namespace ns_BSDismembermentLimbExtraData_ctor

// @f4 0x1402ad560  shared/tempeffects/BSDismember.cpp:678
namespace ns_BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart {
// addr: 0x1402ad560
// src: public symbol name, PC_PDB_2019 0x1402ad560


template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline T* beginptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data);
    }

    __forceinline T* endptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data) + size;
    }

    void Release()
    {
        if (!data)
            return;

        if (size)
        {
            T* pItem = static_cast<T*>(data);
            uint64_t uiCount = size;
            do
            {
                pItem->~T();
                ++pItem;
            } while (--uiCount);
        }

        Deallocate();
        size = 0;
    }
};


enum LIMB_ENUM
{
    LIMB_NONE = -1
};

class BSDismembermentExtraData : public NiExtraData
{
public:
    void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM aeBodyPart);

    LocalBSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> LimbObjectsA[16];
};

class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueNodeDetach(void* pQueue, NiAVObject* pObject);

void BSDismembermentExtraData::BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM aeBodyPart)
{
    LocalBSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& rArray = LimbObjectsA[aeBodyPart];

    BSTArrayIterator<NiPointer<NiAVObject> > it(rArray.beginptr());
    BSTArrayIterator<NiPointer<NiAVObject> > itEnd(rArray.endptr());
    for (; it != itEnd; ++it)
    {
        if (*it)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, *it);
    }

    rArray.Release();
}
}   // namespace ns_BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart

// @f4 0x1402ad630  shared/tempeffects/BSDismember.cpp:126
namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_DISMEMBERMENT_CREATION_DATA {
void BGSObjectInstance_ctor(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);


struct NiTransform // src: PDB 1.10.155
{
	NiMatrix3 m_Rotate;
	__m128 m_TranslateAndScale;
};

struct NiObject
{
	void* m_pVTable;
	volatile long m_uiRefCount;
};

struct NiNode : NiObject {};
struct BSShaderTextureSet : NiObject {};

struct BSPointerHandle
{
	unsigned int iBits;
};

struct ActorValueInfo;

enum LimbEnum { eLimbNone = 0 };
enum CauseOfDeath { eCauseNone = 0 };

// DISMEMBERMENT_CREATION_DATA // src: PDB 1.10.155
struct DISMEMBERMENT_CREATION_DATA
{
	NiTransform ReferencePose;                              // 00
	BSPointerHandle hActor;                                 // 40
	NiNode* spModelRoot;                                    // 48
	NiNode* spDismemberBone;                                // 50
	BSShaderTextureSet* spDismemberTexSet;                  // 58
	BSShaderTextureSet* spMeatCollarTexSet;                 // 60
	BGSObjectInstance DismemberObject;                      // 68
	const ActorValueInfo* pDismemberLocation;               // 78
	float fCutOffset;                                       // 80
	float fCutRadius;                                       // 84
	float fTessellationFactor;                              // 88
	LimbEnum eLimb;                                         // 8c
	CauseOfDeath eDismemberCause;                           // 90
	unsigned int uiSeg;                                     // 94
	bool bAlreadyDismembered;                               // 98
	bool bBodyBloodSpray;                                   // 99
	bool bSpawnEffects;                                     // 9a
	bool bExplode;                                          // 9b
	bool bBloodyMess;                                       // 9c
	bool bModelSwapDismemberment;                           // 9d
	bool bNoBodyStump;                                      // 9e
	bool bFindFirstValidChildBone;                          // 9f

	// src: PC_PDB_2019 0x1402ad630
	DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs);
};

DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs)
{
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[0], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[0]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[1], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[1]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[2], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[2]));
	((float*)&ReferencePose.m_TranslateAndScale)[3] = 1.0f;
	_mm_store_ps((float*)&ReferencePose.m_TranslateAndScale, _mm_load_ps((const float*)&aRhs.ReferencePose.m_TranslateAndScale));

	hActor = aRhs.hActor;

	spModelRoot = aRhs.spModelRoot;
	NiNode* pModelRoot = aRhs.spModelRoot;
	if (pModelRoot != nullptr)
		_InterlockedIncrement(&pModelRoot->m_uiRefCount);
	spModelRoot = pModelRoot;

	spDismemberBone = aRhs.spDismemberBone;
	NiNode* pDismemberBone = aRhs.spDismemberBone;
	if (pDismemberBone != nullptr)
		_InterlockedIncrement(&pDismemberBone->m_uiRefCount);
	spDismemberBone = pDismemberBone;

	spDismemberTexSet = aRhs.spDismemberTexSet;
	BSShaderTextureSet* pDismemberTexSet = aRhs.spDismemberTexSet;
	if (pDismemberTexSet != nullptr)
		_InterlockedIncrement(&pDismemberTexSet->m_uiRefCount);
	spDismemberTexSet = pDismemberTexSet;

	spMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	BSShaderTextureSet* pMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	if (pMeatCollarTexSet != nullptr)
		_InterlockedIncrement(&pMeatCollarTexSet->m_uiRefCount);
	spMeatCollarTexSet = pMeatCollarTexSet;

	BGSObjectInstance_ctor(&DismemberObject, &aRhs.DismemberObject);

	pDismemberLocation = aRhs.pDismemberLocation;
	fCutOffset = aRhs.fCutOffset;
	fCutRadius = aRhs.fCutRadius;
	fTessellationFactor = aRhs.fTessellationFactor;
	eLimb = aRhs.eLimb;
	eDismemberCause = aRhs.eDismemberCause;
	uiSeg = aRhs.uiSeg;
	bAlreadyDismembered = aRhs.bAlreadyDismembered;
	bBodyBloodSpray = aRhs.bBodyBloodSpray;
	bSpawnEffects = aRhs.bSpawnEffects;
	bExplode = aRhs.bExplode;
	bBloodyMess = aRhs.bBloodyMess;
	bModelSwapDismemberment = aRhs.bModelSwapDismemberment;
	bNoBodyStump = aRhs.bNoBodyStump;
	bFindFirstValidChildBone = aRhs.bFindFirstValidChildBone;
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_DISMEMBERMENT_CREATION_DATA

// @f4 0x1402ad7b0  shared/tempeffects/BSDismember.cpp:154
namespace ns_DISMEMBERMENT_CREATION_DATA_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Ref
{
    virtual ~Ref();
    virtual void DeleteThis();
    volatile long refs;
};

struct DISMEMBERMENT_CREATION_DATA
{
    char pad[0x48];
    Ref* spModelRoot;
    Ref* spDismemberBone;
    Ref* spDismemberTexSet;
    Ref* spMeatCollarTexSet;
    char pad68[8];
    Ref* DismemberObject_spInstanceData;
};

void DISMEMBERMENT_CREATION_DATA_dtor(DISMEMBERMENT_CREATION_DATA* h)
{
    Ref* a = h->DismemberObject_spInstanceData;
    if (a && AtomicDecrement(&a->refs) == 0)
        delete a;
    Ref* b = h->spMeatCollarTexSet;
    if (b && AtomicDecrement(&b->refs) == 0)
        b->DeleteThis();
    Ref* c = h->spDismemberTexSet;
    if (c && AtomicDecrement(&c->refs) == 0)
        c->DeleteThis();
    Ref* d = h->spDismemberBone;
    if (d && AtomicDecrement(&d->refs) == 0)
        d->DeleteThis();
    Ref* e = h->spModelRoot;
    if (e && AtomicDecrement(&e->refs) == 0)
        e->DeleteThis();
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_dtor

// @f4 0x1402ad840  shared/tempeffects/BSDismember.cpp:128
namespace ns_DISMEMBERMENT_CREATION_DATA_operator_assign {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    unsigned DecRef() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!remaining) DeleteThis();
        return remaining;
    }
};
template<class T> struct NiPointer {
    T* ptr;
    void operator=(const NiPointer& rhs) {
        T* old = ptr;
        T* next = rhs.ptr;
        if (old != next) {
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) old->DecRef();
        }
    }
};
struct LimbAttachment {
    void* pObject;
    void* spInstanceData;
};
extern LimbAttachment& BGSObjectInstance_operator_assign(LimbAttachment*, const LimbAttachment*);
struct DISMEMBERMENT_CREATION_DATA {
    NiPoint4 ReferencePose_m_Rotate[3];
    float ReferencePose_m_Translate[3], ReferencePose_m_fScale;
    unsigned hActor;
    NiPointer<NiRefObject> objects[4];
    LimbAttachment DismemberObject;
    void* pDismemberLocation;
    unsigned parameters[6];
    unsigned char options[8];
};

// src: reasoned from the transform and reference assignments in the limb processing unit
DISMEMBERMENT_CREATION_DATA& DISMEMBERMENT_CREATION_DATA_operator_assign(DISMEMBERMENT_CREATION_DATA& self, const DISMEMBERMENT_CREATION_DATA& aRhs) {
    for (unsigned i = 0; i < 3; ++i)
        self.ReferencePose_m_Rotate[i] = aRhs.ReferencePose_m_Rotate[i];
    for (unsigned i = 0; i < 3; ++i)
        self.ReferencePose_m_Translate[i] = aRhs.ReferencePose_m_Translate[i];
    self.ReferencePose_m_fScale = aRhs.ReferencePose_m_fScale;
    self.hActor = aRhs.hActor;
    NiRefObject* nx0 = aRhs.objects[0].ptr;
    NiRefObject* od0 = self.objects[0].ptr;
    if (od0 != nx0) {
        if (nx0)
            _InterlockedIncrement(&nx0->refCount);
        self.objects[0].ptr = nx0;
        if (od0)
            od0->DecRef();
    }
    self.objects[1] = aRhs.objects[1];
    self.objects[2] = aRhs.objects[2];
    self.objects[3] = aRhs.objects[3];
    BGSObjectInstance_operator_assign(&self.DismemberObject, &aRhs.DismemberObject);
    self.pDismemberLocation = aRhs.pDismemberLocation;
    for (unsigned i = 0; i < 6; ++i)
        self.parameters[i] = aRhs.parameters[i];
    for (unsigned i = 0; i < 8; ++i)
        self.options[i] = aRhs.options[i];
    return self;
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_operator_assign

// @f4 0x1402ada70  shared/tempeffects/BSDismember.cpp:951
namespace ns_BGSDismembermentManager_ctor {
// Lock-free state ring holding per-dismemberment work states; this unit only needs its
// footprint and constructor. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing
struct DismemberStateRing {
    unsigned char ringStorage[0x8380];
};

// Pending finalize work per reference. // src: PDB 1.10.155 FinalizeDismembermentData
struct FinalizeDismembermentData;

// One scatter-table entry: reference handle key, finalize work value, chain link.
// src: PDB 1.10.155 BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage>
struct FinalizeDismembermentMapEntry {
    unsigned int Key;                        // BSPointerHandle<TESObjectREFR>
    FinalizeDismembermentData* Value;
    FinalizeDismembermentMapEntry* pNext;
};

// Scatter table backing the finalize map; the empty policy bases leave one aligned gap
// before uiSize and another before pTable.
// src: PDB 1.10.155 BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
struct FinalizeDismembermentScatterTable {
    unsigned char gap0[4];                   // empty BSTScatterTableTraits + BSTScatterTableDefaultHashPolicy bases
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    FinalizeDismembermentMapEntry* pTerminator;
    unsigned char gap18[8];                  // empty BSTScatterTableHeapAllocator base
    FinalizeDismembermentMapEntry* pTable;
};

// Hash map from reference handles to pending finalize work.
// src: PDB 1.10.155 BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable>
struct FinalizeDismembermentMap {
    unsigned char gap0[8];                   // empty BSTHashMapTraits base
    FinalizeDismembermentScatterTable scatterTable;

    void Reset();
};


// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager {
    unsigned char gapSingletonBase[0x80];
    DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeDismembermentMap FinalizeDismembermentMap;
};

// Singleton instance slot filled by InitSDM. // src: PDB 1.10.155 BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInstancePtr::pinstanceS
extern BGSDismembermentManager* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;

// Shared sentinel entry an empty scatter table stores as its terminator.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern FinalizeDismembermentMapEntry BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;

// Construct the empty state ring. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing::DismemberStateRing
void __fastcall BGSDismembermentManager_DismemberStateRing_ctor(DismemberStateRing* aRing);

// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager;

// Empty the map for a fresh manager: point the terminator at the shared sentinel and
// clear the bookkeeping fields. // src: PDB 1.10.155 BSTHashMap<...> default constructor
void FinalizeDismembermentMap::Reset()
{
    scatterTable.pTerminator = &BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
    scatterTable.uiSize = 0;
    scatterTable.uiFree = 0;
    scatterTable.uiLastFree = 0;
    scatterTable.pTable = NULL;
}

// Construct the dismemberment manager: register the singleton slot, build the state ring
// and reset the finalize map. // src: PDB 1.10.155 BGSDismembermentManager::BGSDismembermentManager
BGSDismembermentManager* __fastcall BGSDismembermentManager_ctor(BGSDismembermentManager* apManager)
{
    BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = apManager;
    BGSDismembermentManager_DismemberStateRing_ctor(&apManager->StateRing);
    apManager->FinalizeDismembermentMapLock.uiLock = 0;
    apManager->FinalizeDismembermentMap.Reset();
    return apManager;
}
}   // namespace ns_BGSDismembermentManager_ctor

// @f4 0x1402adad0  shared/tempeffects/BSDismember.cpp:953
namespace ns_BGSDismembermentManager_dtor {
struct BGSDismembermentManager;

struct Member8410_Object
{
	char data[0x8];
};

struct BGSDismembermentManager
{
	char pad00[0x8410];
	Member8410_Object k8410;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
unsigned __int64 BSTScatterTableBase_dtor_FinalizeDismembermentData(void*);

void BGSDismembermentManager_dtor(BGSDismembermentManager* apThis)
{
	unsigned __int64 k84102 = BSTScatterTableBase_dtor_FinalizeDismembermentData(&apThis->k8410);
	unsigned __int64 v0 = k84102;
	BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = 0;
}
}   // namespace ns_BGSDismembermentManager_dtor

// @f4 0x1402adb30  shared/tempeffects/BSDismember.cpp:959
namespace ns_BGSDismembermentManager_QueueDismemberment {
class BGSDismembermentManager;
extern void BGSDismembermentManager_DismemberStateRing_TryPush(void*);
struct DISMEMBERMENT_CREATION_DATA { char pad[0x8c]; int32_t eLimb; char pad2[0xd]; uint8_t bModelSwapDismemberment; };
void BGSDismembermentManager_QueueDismemberment(BGSDismembermentManager* a, const DISMEMBERMENT_CREATION_DATA& arInput)
{
    if (arInput.eLimb > 0xf && arInput.bModelSwapDismemberment == 0) return;
    BGSDismembermentManager_DismemberStateRing_TryPush((char*)a + 0x80);
}
}   // namespace ns_BGSDismembermentManager_QueueDismemberment

// @f4 0x1402adb60  shared/tempeffects/BSDismember.cpp:986
namespace ns_BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment {
struct DismemberState
{
    char pad00[0x40];
    uint32_t CreationData_hActor;                // 0x40
    char pad44[0x8c - 0x44];
    uint32_t CreationData_eLimb;             // 0x8c
};

struct Out;

class BGSDismembermentManager
{
public:
    void BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const layout::BSPointerHandle_Actor* id, Out* out);

    char pad0000[0x80];
    char lockArea[0x7a00];      // 0x80
    DismemberState* StateRing_PendingA[256];     // 0x7a80
    char pad8280[0x82c0 - 0x8280];
    volatile uint64_t StateRing_Committed;   // 0x82c0
    char pad82c8[0x8340 - 0x82c8];
    uint64_t StateRing_PostProcessCursor;             // 0x8340
    char pad8348[0x8380 - 0x8348];
    int64_t StateRing_ConsumptionBarrier;       // 0x8380
};

void BGSDismembermentManager_DismemberStateRing_LockForIteration(char* lockOwner);
uint32_t* BSTObjectArena_Reserve_BGSBodyPartDefs(Out* out);

void BGSDismembermentManager::BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const layout::BSPointerHandle_Actor* ahActor, Out* arQueuedBodyParts)
{
    BGSDismembermentManager_DismemberStateRing_LockForIteration(lockArea);
    for (uint64_t curr = StateRing_PostProcessCursor; curr != StateRing_Committed; ++curr)
    {
        DismemberState* e = StateRing_PendingA[(uint8_t)curr];
        if (e->CreationData_hActor == ahActor->iBits)
        {
            uint32_t* dst = BSTObjectArena_Reserve_BGSBodyPartDefs(arQueuedBodyParts);
            if (dst)
                *dst = e->CreationData_eLimb;
        }
    }
    _InterlockedDecrement64((long long*)&StateRing_ConsumptionBarrier);
}
}   // namespace ns_BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment

// @f4 0x1402adde0  shared/tempeffects/BSDismember.cpp:1203
namespace ns_BGSDismembermentManager_ProcessQueuedPostDismemberments {
namespace BSGraphics
{
    class StructuredBuffer;

    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d14e40
        bool IsBufferWritePending(StructuredBuffer& buffer);
    };
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSDismember
{
    // src: PC_PDB_2019. Partial layout of the compute state.
    struct DismemberCSData
    {
        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        uintptr_t unknownA0, unknownA8, unknownB0, unknownB8;
        uintptr_t unknownC0, unknownC8, unknownD0, unknownD8;
        uintptr_t unknownE0, unknownE8, unknownF0, unknownF8;
        BSGraphics::StructuredBuffer* writeBuffer; // src: checked for pending writes
    };

    // src: reports the first outstanding write in a compute state array
    class PendingWriteVisitor
    {
    public:
        explicit PendingWriteVisitor(int& pending) : pending(pending) {}

        bool operator()(DismemberCSData* state) const
        {
            pending = BSGraphics_gRenderer.IsBufferWritePending(*state->writeBuffer);
            return pending != 0;
        }

    private:
        int& pending;
    };
}

// src: PC_PDB_2019. The shared header provides the array's allocator and count.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return size == 0 ? nullptr : static_cast<T*>(this->data);
    }

    T* end()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data) + size;
    }

    // src: traverses a bounded range and retains the stopping position
    class IteratorRange
    {
    public:
        IteratorRange(T*& first, T* const& last) : current(first), last(last) {}

        template <class Visitor>
        void VisitUntil(const Visitor& visitor)
        {
            for (; current != last; ++current) {
                if (visitor(*current))
                    break;
            }
        }

    private:
        T*& current;
        T* const& last;
    };

    template <class Visitor>
    void VisitUntil(const Visitor& visitor)
    {
        T* current = begin();
        T* last = end();
        IteratorRange(current, last).VisitUntil(visitor);
    }
};

namespace BSTLocklessQueue
{
    // src: PC_PDB_2019. The counters occupy separate cache lines.
    template <class T, unsigned int Capacity, unsigned int SpinCount>
    class PtrMultiProdCons
    {
    public:
        void Add(T* item); // src: PC_PDB_2019 0x1402bdd50

        T* QueueA[Capacity];
        __declspec(align(128)) volatile unsigned int uiQueueStart;
        __declspec(align(128)) volatile unsigned int uiQueueFetched;
        __declspec(align(128)) volatile unsigned int uiQueueEnd;
        __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    };
}


// src: PC_PDB_2019
class BGSDismembermentManager
    : public BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ProcessQueuedPostDismemberments();

private:
    // src: PC_PDB_2019. Partial layout of a queued dismemberment.
    class DismemberState
    {
    public:
        ~DismemberState(); // src: PC_PDB_2019 0x1402afa50

        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, CreationData_spModelRoot, CreationData_spDismemberBone, CreationData_spDismemberTexSet;
        uintptr_t CreationData_spMeatCollarTexSet, CreationData_DismemberObject_pObject, CreationData_DismemberObject_spInstanceData, CreationData_pDismemberLocation;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        BSTArray<BSDismember::DismemberCSData*> PostProcessShapeDataArray; // src: checked for pending writes
        uintptr_t PostProcessDecalArray_pBuffer, unknownC0, unknownC8, spPrevLimb, pLimbRoot;
    };

    // src: PC_PDB_2019. The slot and counter names describe the queue operations.
    class DismemberStateRing
    {
    public:
        BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> Free;
        DismemberState BufferA[128];
        DismemberState* PendingA[256];
        __declspec(align(64)) volatile int64_t reserved;
        __declspec(align(64)) volatile int64_t Committed;
        __declspec(align(64)) volatile int64_t ProcessCursor;
        __declspec(align(64)) volatile int64_t PostProcessCursor;
        __declspec(align(64)) volatile int64_t ConsumptionBarrier;

        bool TryConsume()
        {
            const bool locked = _InterlockedCompareExchange64(&ConsumptionBarrier, 0x1000000000000000LL, 0) == 0;
            if (!locked)
                return false;

            uint64_t slot = PostProcessCursor;
            slot &= 255;
            PendingA[slot] = nullptr;
            _mm_mfence();
            ++PostProcessCursor;
            _InterlockedExchange64(&ConsumptionBarrier, 0);
            return true;
        }
    };

    void ApplyPostDismemberment(DismemberState& state); // src: PC_PDB_2019 0x1402b06b0
    DismemberStateRing StateRing;
};

// src: PC_PDB_2019 0x1402adde0
void BGSDismembermentManager::ProcessQueuedPostDismemberments()
{
    const int64_t processed = StateRing.ProcessCursor;
    if (StateRing.PostProcessCursor == processed)
        return;

    int fencePending = 0;
    uint64_t slot = StateRing.PostProcessCursor;
    slot &= 255;
    DismemberState* state = StateRing.PendingA[slot];
    state->PostProcessShapeDataArray.VisitUntil(BSDismember::PendingWriteVisitor(fencePending));

    if (fencePending)
        return;

    DismemberStateRing& ring = StateRing;
    if (ring.TryConsume()) {
        ApplyPostDismemberment(*state);
        state->~DismemberState();
        ring.Free.Add(state);
    }
}
}   // namespace ns_BGSDismembermentManager_ProcessQueuedPostDismemberments

// @f4 0x1402af2a0  shared/tempeffects/BSDismember.cpp:3257
namespace ns_BGSDismembermentManager_RemoveStumpAndMeatCuff {
struct Object;
struct Arg;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    uint32_t* aeLimb;
    Arg* ahActor;
};

void BSVisit_TraverseScenegraphGeometries_lambda_10018551(Target* target, Pack* pack);

// Runs the worker on the target with the argument and value.
void BGSDismembermentManager_RemoveStumpAndMeatCuff(Object* object, Arg* ahActor, Target* apObject, uint32_t aeLimb)
{
    Pack pack = { &aeLimb, ahActor };
    BSVisit_TraverseScenegraphGeometries_lambda_10018551(apObject, &pack);
}
}   // namespace ns_BGSDismembermentManager_RemoveStumpAndMeatCuff

// @f4 0x1402af9e0  shared/tempeffects/BSDismember.cpp:820
namespace ns_BGSDismembermentManager_DismemberState_ctor {
// Constructor of an alias-area data block (next to the BGSRefCollectionAlias code): runs the base part's constructor
// (DISMEMBERMENT_CREATION_DATA_ctor), constructs two BSTArrays and clears the two pointers after them. Class name unknown.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct AliasDataBase;
AliasDataBase* DISMEMBERMENT_CREATION_DATA_ctor(AliasDataBase* base) throw();

struct AliasDataBase
{
    AliasDataBase() { DISMEMBERMENT_CREATION_DATA_ctor(this); }

    char unk00[0xa0];
};

struct AliasData : AliasDataBase
{
    AliasData();

    HeapArray<void*> first;     // a0
    HeapArray<void*> second;    // b8
    void* unkd0;                // d0
    void* unkd8;                // d8
};

AliasData::AliasData() : unkd0(0), unkd8(0)
{
}
}   // namespace ns_BGSDismembermentManager_DismemberState_ctor

// @f4 0x1402afae0  shared/tempeffects/BSDismember.cpp:830
namespace ns_BGSDismembermentManager_DismemberStateRing_ctor {
namespace BSTLocklessQueue {
template <class T, int Capacity, int Mode>
class PtrMultiProdCons {
  __declspec(align(64)) T *QueueA[Capacity];
  volatile unsigned uiQueueStart;
  char startIsolation[124];
  volatile unsigned uiQueueFetched;
  char fetchedIsolation[124];
  volatile unsigned uiQueueEnd;
  char endIsolation[124];
  volatile unsigned uiQueueAlloced;
  char allocationIsolation[124];

public:
  PtrMultiProdCons() {
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
  }
};
}

template <class T> struct BSTAtomicValue {
  T value;
  BSTAtomicValue() : value(0) {}
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(void *self, void *apElement);

class BGSDismembermentManager {
public:
  class DismemberState {
  public:
    unsigned char stateData[0xe0];
  };

  struct DismemberStateRing {
    BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> Free;
    DismemberState BufferA[128];
    DismemberState *PendingA[256];
    __declspec(align(64)) BSTAtomicValue<unsigned __int64> Claimed;
    __declspec(align(64)) volatile unsigned __int64 Committed;
    __declspec(align(64)) unsigned __int64 ProcessCursor;
    __declspec(align(64)) volatile unsigned __int64 PostProcessCursor;
    __declspec(align(128)) BSTAtomicValue<unsigned __int64> ConsumptionBarrier;

    DismemberStateRing();
  };
};

// src: PC_PDB_2019 0x1402afae0
BGSDismembermentManager::DismemberStateRing::DismemberStateRing() : Committed(0), ProcessCursor(0), PostProcessCursor(0) {
  DismemberState *pBegin = BufferA;
  DismemberState *pEnd = pBegin + 128;
  for (DismemberState *pState = pBegin; pState != pEnd; ++pState)
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(&Free, pState);
  DismemberState **ppBegin = PendingA;
  DismemberState **ppEnd = ppBegin + 256;
  for (DismemberState **ppPending = ppBegin; ppPending != ppEnd; ++ppPending)
    *ppPending = 0;
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_ctor

// @f4 0x1402afe90  shared/tempeffects/BSDismember.cpp:894
namespace ns_BGSDismembermentManager_DismemberStateRing_DeallocateState {
void BGSDismembermentManager_DismemberState_dtor(void*, void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(void*, void*);

void BGSDismembermentManager_DismemberStateRing_DeallocateState(void* apArg1, void* apState)
{
    BGSDismembermentManager_DismemberState_dtor(apState, apState);
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(apArg1, apState);
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_DeallocateState

// @f4 0x1402afed0  shared/tempeffects/BSDismember.cpp:936
namespace ns_BGSDismembermentManager_DismemberStateRing_LockForIteration {
// addr: 0x1402afed0
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
    struct DismemberStateRing { uint8_t pad[0x8300]; volatile int64_t ConsumptionBarrier;
    void LockForIteration();
};
// src: reasoned lock acquire with backoff
void DismemberStateRing::LockForIteration()
{
    const uint64_t mask = 0xefffffffffffffffULL;
    uint32_t sleeper = 0;
    uint64_t curr = ConsumptionBarrier & mask;
    uint64_t witness = _InterlockedCompareExchange64(&ConsumptionBarrier, curr + 1, curr);
    while (witness != curr) {
        uint32_t ms;
        if (sleeper < 10000) { ++sleeper; ms = 0; }
        else ms = 1;
        Sleep(ms);
        curr = witness & mask;
        witness = _InterlockedCompareExchange64(&ConsumptionBarrier, curr + 1, curr);
    }
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_LockForIteration

// @f4 0x1402aff70  shared/tempeffects/BSDismember.cpp:1624
namespace ns_BGSDismembermentManager_CollectShapes {
// Runs the visit BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb over the source's container with a context made of the arguments, then reports
// whether the result collected anything.

struct BSTArray_NiPointer_BSSubIndexTriShape
{
	uint64_t pBuffer;  // 00
	uint64_t unk08;  // 08
	uint32_t iSize;  // 10
};


struct VisitContext
{
	uint32_t* aRootNode;      // 00
	DISMEMBERMENT_CREATION_DATA* arInput;   // 08
	void* arDecalArray;            // 10
	BSTArray_NiPointer_BSSubIndexTriShape* arShapeArray;   // 18
};

void BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(void* a_container, VisitContext* a_context);

struct BGSDismembermentManager
{
	bool BGSDismembermentManager_CollectShapes(DISMEMBERMENT_CREATION_DATA* a_source, void* a_data, BSTArray_NiPointer_BSSubIndexTriShape* a_result, uint32_t a_filter);
};

bool BGSDismembermentManager::BGSDismembermentManager_CollectShapes(DISMEMBERMENT_CREATION_DATA* arInput, void* arDecalArray, BSTArray_NiPointer_BSSubIndexTriShape* arShapeArray, uint32_t aRootNode)
{
	VisitContext context = { &aRootNode, arInput, arDecalArray, arShapeArray };
	BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(arInput->spModelRoot, &context);
	return arShapeArray->iSize ? true : false;
}
}   // namespace ns_BGSDismembermentManager_CollectShapes

// @f4 0x1402affc0  shared/tempeffects/BSDismember.cpp:1689
namespace ns_BGSDismembermentManager_FindValidOffset {
class BGSDismembermentManager;
class NiNode;
// Shared float constant read at the start of the function.

// Callee taking a context pointer, a parameter record and a value.
void BSTArray_ForEach_lambda_49bfad98(void* context, void* record, uint64_t value);

// Forwards the value and the extra argument to BSTArray_ForEach_lambda_49bfad98 through a record of references
// and returns the flag the callee sets.
bool BGSDismembermentManager_FindValidOffset(BGSDismembermentManager* unused, const NiNode* apBone, uint64_t arInput, void* arShapeArray, uint64_t aOffset)
{
    float flastdiff = FLT_MAX;
    bool done = false;

    uint64_t args[5] = {
        arInput,
        (uint64_t)&apBone,
        aOffset,
        (uint64_t)&flastdiff,
        (uint64_t)&done,
    };

    BSTArray_ForEach_lambda_49bfad98(arShapeArray, args, arInput);
    return done;
}
}   // namespace ns_BGSDismembermentManager_FindValidOffset

// @f4 0x1402b0030  shared/tempeffects/BSDismember.cpp:1720
namespace ns_BGSDismembermentManager_FindDismemberBone {
class BSSubIndexTriShape;struct DISMEMBERMENT_CREATION_DATA;
struct BoneVisitor {DISMEMBERMENT_CREATION_DATA const* arInput;NiTransform* boneTransform;bool* bfoundbone;};
extern int BSDismember_lambda_566f5ad3_operator_call(BoneVisitor*,NiPointer<BSSubIndexTriShape> const*);
template<class T,class A>class BSTArray:public A,public BSTArrayBase {public:
    T const* begin() const { T const* r=0; if(size) r=static_cast<T const*>(data); return r; }
    T const* end() const { T const* r=0; if(size) r=static_cast<T const*>(data)+size; return r; }
};
class BGSDismembermentManager {bool FindDismemberBone(DISMEMBERMENT_CREATION_DATA const&,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const&,NiTransform&);};
// src: PC_PDB_2019 0x1402b0030
bool BGSDismembermentManager::FindDismemberBone(DISMEMBERMENT_CREATION_DATA const& arInput,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const& arShapeArray,NiTransform& boneTransform)
{
    bool bfoundbone=false;
    BoneVisitor visitor={&arInput,&boneTransform,&bfoundbone};
    NiPointer<BSSubIndexTriShape> const* first=arShapeArray.begin(); NiPointer<BSSubIndexTriShape> const* last=arShapeArray.end();
    if(first!=last){for(;first!=last;++first){if(BSDismember_lambda_566f5ad3_operator_call(&visitor,first)!=1)break;} return bfoundbone;}
    return false;
}
}   // namespace ns_BGSDismembermentManager_FindDismemberBone

// @f4 0x1402b00b0  shared/tempeffects/BSDismember.cpp:1770
namespace ns_BGSDismembermentManager_FillConstantBuffer {
struct NiPoint4 {
  union {
    __m128 v;
    struct {
      float x, y, z, w;
    };
  };
};

namespace BSDismember {
struct DismemberCSData {
  char pad0[0x20];
  NiPoint4 RefPose_m_Rotate[3];
  char pad50[0xd0 - 0x50];
  unsigned int OriginalStride;
  unsigned int NewStride;
  unsigned __int64 OriginalVertexDesc;
  unsigned __int64 NewVertexDesc;
  char padE8[0x110 - 0xe8];
  unsigned int NewBodyIndexBufferSize;
  char pad114[0x1d0 - 0x114];
  NiPoint4 Vec0;
  NiPoint4 Vec1;
};
struct ComputeSegmentData {
  unsigned int StartIndexNumPrimitives, ForceNoCut, ForceBody, ForceLimb;
};
}

class BGSDismembermentManager {
  void FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                          BSDismember::ComputeSegmentData *const apComputeSegmentData,
                          const unsigned int &numSegments,
                          const unsigned int &aConstantBufferSizeMax,
                          unsigned char *apConstantBuffer);
};

template <class T> static inline void AddToBuffer(unsigned char *apBuffer, unsigned int &auiOffset, const T &aValue) {
  *reinterpret_cast<T *>(apBuffer + auiOffset) = aValue;
  auiOffset += sizeof(T);
}

static inline void AlignBuffer(unsigned int &auiOffset) { auiOffset = (auiOffset + 15) & ~15u; }

// src: PC_PDB_2019 0x1402b00b0
void BGSDismembermentManager::FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                                                 BSDismember::ComputeSegmentData *const apComputeSegmentData,
                                                 const unsigned int &numSegments,
                                                 const unsigned int &aConstantBufferSizeMax,
                                                 unsigned char *apConstantBuffer) {
  unsigned int offset = 0;
  const unsigned int ui0 = (unsigned int)((arDismemberData.OriginalVertexDesc >> 14) & 0x3c);
  const unsigned int ui1 = (unsigned int)((arDismemberData.OriginalVertexDesc >> 18) & 0x3c);
  const unsigned int ui2 = (unsigned int)((arDismemberData.OriginalVertexDesc >> 6) & 0x3c);
  const unsigned int ui3 = (unsigned int)((arDismemberData.OriginalVertexDesc >> 10) & 0x3c);
  const unsigned int ui4 = (unsigned int)((arDismemberData.OriginalVertexDesc >> 22) & 0x3c);
  const unsigned int ui5 = (unsigned int)((arDismemberData.OriginalVertexDesc >> 26) & 0x3c);
  const unsigned int ui6 = (unsigned int)((arDismemberData.NewVertexDesc >> 34) & 0x3c);
  const unsigned int uiD0 = arDismemberData.OriginalStride;
  NiPoint4 tmp;
  tmp.x = arDismemberData.RefPose_m_Rotate[0].x;
  tmp.y = arDismemberData.RefPose_m_Rotate[1].x;
  (&tmp.z)[0] = arDismemberData.RefPose_m_Rotate[2].x;
  AddToBuffer(apConstantBuffer, offset, tmp.v);
  tmp.x = arDismemberData.RefPose_m_Rotate[0].y;
  tmp.y = arDismemberData.RefPose_m_Rotate[1].y;
  tmp.z = arDismemberData.RefPose_m_Rotate[2].y;
  AddToBuffer(apConstantBuffer, offset, tmp.v);
  tmp.x = arDismemberData.RefPose_m_Rotate[0].z;
  tmp.y = arDismemberData.RefPose_m_Rotate[1].z;
  tmp.z = arDismemberData.RefPose_m_Rotate[2].z;
  AddToBuffer(apConstantBuffer, offset, tmp.v);
  AddToBuffer(apConstantBuffer, offset, arDismemberData.Vec0.v);
  AddToBuffer(apConstantBuffer, offset, arDismemberData.Vec1.v);
  AddToBuffer(apConstantBuffer, offset, uiD0);
  AddToBuffer(apConstantBuffer, offset, ui0);
  AddToBuffer(apConstantBuffer, offset, ui1);
  AddToBuffer(apConstantBuffer, offset, ui2);
  AddToBuffer(apConstantBuffer, offset, ui3);
  AddToBuffer(apConstantBuffer, offset, ui4);
  AddToBuffer(apConstantBuffer, offset, ui5);
  AddToBuffer(apConstantBuffer, offset, ui6);
  AddToBuffer(apConstantBuffer, offset, arDismemberData.NewStride);
  AlignBuffer(offset);
  AddToBuffer(apConstantBuffer, offset, 1u);
  AddToBuffer(apConstantBuffer, offset, numSegments);
  AddToBuffer(apConstantBuffer, offset, arDismemberData.NewBodyIndexBufferSize);
  AlignBuffer(offset);
  for (unsigned int i = 0; i < 12; ++i) {
    AddToBuffer(apConstantBuffer, offset, apComputeSegmentData[i].StartIndexNumPrimitives);
    AddToBuffer(apConstantBuffer, offset, apComputeSegmentData[i].ForceNoCut);
    AddToBuffer(apConstantBuffer, offset, apComputeSegmentData[i].ForceBody);
    AddToBuffer(apConstantBuffer, offset, apComputeSegmentData[i].ForceLimb);
  }
}
}   // namespace ns_BGSDismembermentManager_FillConstantBuffer

// @f4 0x1402b04a0  shared/tempeffects/BSDismember.cpp:1284
namespace ns_BGSDismembermentManager_ApplyDismemberment {
struct BSFadeNode;
struct TESObjectREFR;
struct Manager;
struct DismemberState;

extern uint64_t FixedStrings_strLimbNodeName;

struct Handle
{
    void* unk00;
};

struct DismemberState
{
    uint8_t unk00[0x40];
    Handle CreationData_hActor;
    uint8_t unk48[0x44];
    uint32_t CreationData_eLimb;
    uint8_t unk90[0x0d];
    uint8_t CreationData_bModelSwapDismemberment;
};

struct NiRefObject
{
    virtual void LocalUnk00() {}
    virtual void DeleteThis() {}

    long m_uiRefCount;
};

struct TESObjectREFR
{
    virtual void v000() = 0; virtual void GetFormComponentType() = 0; virtual void InitializeDataComponent() = 0; virtual void ClearDataComponent() = 0; virtual void InitComponent() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void InitializeData() = 0; virtual void ClearData() = 0; virtual void Load() = 0;
    virtual void LoadPartial() = 0; virtual void LoadEdit() = 0; virtual void CreateDuplicateForm() = 0; virtual void AddChange() = 0; virtual void RemoveChange() = 0; virtual void FindInFileFast() = 0; virtual void CheckSaveGame() = 0; virtual void SaveGame() = 0; virtual void LoadGame() = 0; virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0; virtual void Revert() = 0; virtual void InitItemImpl() = 0; virtual void GetRevertFile() = 0; virtual void GetDescriptionOwnerFile() = 0; virtual void GetSavedFormType() = 0; virtual void GetFormDetailedString() = 0; virtual void GetKnown() = 0; virtual void GetRandomAnim() = 0; virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0; virtual void IsHeadtrackMarker() = 0; virtual void GetDangerous() = 0; virtual void QHasCurrents() = 0; virtual void GetObstacle() = 0; virtual void QIsLODLandObject() = 0; virtual void GetOnLocalMap() = 0; virtual void GetMustUpdate() = 0; virtual void SetOnLocalMap() = 0; virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0; virtual void SetAltered() = 0; virtual void SaveObjectBound() = 0; virtual void LoadObjectBound() = 0; virtual void SavePreviewTransform() = 0; virtual void LoadPreviewTransform() = 0; virtual void IsBoundObject() = 0; virtual void IsObject() = 0; virtual void IsMagicItem() = 0; virtual void IsWater() = 0;
    virtual void v050() = 0; virtual void v051() = 0; virtual void GetRefCount() = 0; virtual void GetTextForParsedSubTag() = 0; virtual void Copy() = 0; virtual void BelongsInGroup() = 0; virtual void CreateGroupData() = 0; virtual void GetFormEditorIDLength() = 0; virtual void GetFormEditorID() = 0; virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0; virtual void IsParentFormTree() = 0; virtual void IsFormTypeChild() = 0; virtual void LoopingActivate() = 0; virtual void Activate() = 0; virtual void SetFormID() = 0; virtual void GetObjectTypeName() = 0; virtual void QAvailableInGame() = 0; virtual void GetObjectTemplate() = 0; virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0; virtual void GetFilledSlots() = 0; virtual void GetFilledSlotsImpl() = 0; virtual void GetDesirability() = 0; virtual void Predestroy() = 0; virtual void PreModelLoaderQueueing() = 0; virtual void v076() = 0; virtual void v077() = 0; virtual void IsTalking() = 0; virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0; virtual void UpdateSoundCallBack() = 0; virtual void SetDialoguewithPlayer() = 0; virtual void AddDynamicIdleCRC() = 0; virtual void GetPreviousDynamicIdleCRCS() = 0; virtual void GetFullLODRef() = 0; virtual void SetFullLODRef() = 0; virtual void GetSequencer() = 0; virtual void QCanUpdateSync() = 0; virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0; virtual void CheckForCurrentAliasPackage() = 0; virtual void GetCurrentScene() = 0; virtual void SetCurrentScene() = 0; virtual void UpdateInDialogue() = 0; virtual void GetExclusiveBranch() = 0; virtual void SetExclusiveBranch() = 0; virtual void StopCurrentDialogue() = 0; virtual void FadeCurrentDialogue() = 0; virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0; virtual void SetActorCause() = 0; virtual void GetActorCause() = 0; virtual void GetActorWidthOrRefDiameter() = 0; virtual void GetActorHeightOrRefBound() = 0; virtual void GetStartingAngle() = 0; virtual void GetStartingLocation() = 0; virtual void SetStartingPosition() = 0; virtual void UpdateRefLight() = 0; virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0; virtual void AddWornItem() = 0; virtual void v112() = 0; virtual void v113() = 0; virtual void SetEquipStateLocked() = 0; virtual void SendContainerChangedEvent() = 0; virtual void UnequipArmorFromSlot() = 0; virtual void RemoveAllObjectsWorn() = 0; virtual void PostRemoveWornObject() = 0; virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0; virtual void AdjustItemWeight() = 0; virtual void AddObjecttoContainer() = 0; virtual void GetLookingAtLocation() = 0; virtual void GetMagicCaster() = 0; virtual void GetMagicTarget() = 0; virtual void IsChild() = 0; virtual void GetTemplateActorBase() = 0; virtual void SetTemplateActorBase() = 0; virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0; virtual void ClampToGround() = 0; virtual void DetachHavok() = 0; virtual void InitHavok() = 0; virtual void Load3D() = 0; virtual void Release3DRelatedData() = 0; virtual void Set3D() = 0; virtual void ShouldBackgroundClone() = 0; virtual void IsReadyForAttach() = 0;
    virtual BSFadeNode* getRoot(void* arg) = 0;

    uint8_t DeleteThis[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x05];
    NiRefObject refBase;
};

struct BSFadeNode
{
    virtual void LocalUnk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk18() = 0;
    virtual BSFadeNode* IsNode() = 0;

    long m_uiRefCount;
};

struct NiPointer_NiNode
{
    BSFadeNode* m_pObject;

    NiPointer_NiNode() {}
    void release()
    {
        BSFadeNode* held = m_pObject;
        if (held)
        {
            long remaining = _InterlockedDecrement(&held->m_uiRefCount);
            if (remaining == 0)
                held->DeleteThis();
        }
    }
    void assign(BSFadeNode* next)
    {
        BSFadeNode* previous = m_pObject;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            (&m_pObject)[0] = next;
            if (previous)
            {
                long remaining = _InterlockedDecrement(&previous->m_uiRefCount);
                if (remaining == 0)
                    previous->DeleteThis();
            }
        }
    }
};

struct Context
{
    NiPointer_NiNode* sppreviousLimbReplacement;
    DismemberState* arInput;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(Handle* handle, TESObjectREFR** out);
BSFadeNode* BSUtilities_GetObjectByName(BSFadeNode* root, const uint64_t* name, bool first, bool second);
void NiNode_ForEachChild_lambda_ec2ceb63(BSFadeNode* node, Context* context);
void TESObjectREFR_FixDisplayedHeadParts(TESObjectREFR* actor, void* faceNode, bool first, bool second);
NiPointer_NiNode* BGSDismembermentManager_DoModelSwapDismemberment(Manager* self, NiPointer_NiNode* out, DismemberState* data);
bool BGSDismembermentManager_DoCut(Manager* self, DismemberState* data, NiPointer_NiNode* previous);
void BGSDismembermentManager_HandleLimbReplacement(Manager* self, DismemberState* data, NiPointer_NiNode* current, NiPointer_NiNode* previous);
void BGSDismembermentManager_FinalizeDismemberment(Manager* self, DismemberState* data, NiPointer_NiNode* current, NiPointer_NiNode* previous);
void BSFadeNode_AtomicUpdateGeomArray(BSFadeNode* node, bool update);

// src: PC_PDB_2019 0x1402b04a0
void BGSDismembermentManager_ApplyDismemberment(Manager* self, DismemberState* arInput)
{
    NiPointer_NiNode splimbReplacement;
    NiPointer_NiNode sppreviousLimbReplacement;
    TESObjectREFR* spactorhandle = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&arInput->CreationData_hActor, &spactorhandle);
    if (!spactorhandle)
        return;

    TESObjectREFR* subject = spactorhandle->cFormType == 0x41 ? spactorhandle : 0;
    BSFadeNode* root = subject->getRoot(0);
    if (root)
    {
        (&splimbReplacement.m_pObject)[0] = 0;
        (&sppreviousLimbReplacement.m_pObject)[0] = 0;

        BSFadeNode* face = BSUtilities_GetObjectByName(root, &FixedStrings_strLimbNodeName, true, true);
        if (face)
        {
            BSFadeNode* child = face->IsNode();
            if (child)
            {
                Context context;
                (&context.arInput)[0] = arInput;
                (&context.sppreviousLimbReplacement)[0] = &sppreviousLimbReplacement;
                NiNode_ForEachChild_lambda_ec2ceb63(child, &context);
            }
        }

        if (arInput->CreationData_bModelSwapDismemberment)
        {
            if (arInput->CreationData_eLimb == 1)
                TESObjectREFR_FixDisplayedHeadParts(subject, 0, false, true);
            NiPointer_NiNode temp;
            NiPointer_NiNode* result = BGSDismembermentManager_DoModelSwapDismemberment(self, &temp, arInput);
            splimbReplacement.assign(result->m_pObject);
            temp.release();
        }
        else
        {
            BGSDismembermentManager_DoCut(self, arInput, &sppreviousLimbReplacement);
        }

        BGSDismembermentManager_HandleLimbReplacement(self, arInput, &splimbReplacement, &sppreviousLimbReplacement);
        BGSDismembermentManager_FinalizeDismemberment(self, arInput, &splimbReplacement, &sppreviousLimbReplacement);
        BSFadeNode_AtomicUpdateGeomArray(root, false);
        sppreviousLimbReplacement.release();
        splimbReplacement.release();
    }

    NiRefObject* base = &spactorhandle->refBase;
    long remaining = _InterlockedDecrement(&base->m_uiRefCount);
    if ((remaining & 0x3ff) == 0)
        base->DeleteThis();
}
}   // namespace ns_BGSDismembermentManager_ApplyDismemberment

// @f4 0x1402b0b30  shared/tempeffects/BSDismember.cpp:1425
namespace ns_BGSDismembermentManager_MergePreviousSeveredLimbs {
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *m_pkParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct BoneMapNode {
  void *entries[6];
  BoneMapNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class BoneMap;
extern void BSTBTreePolicy_dtor_BSDismember(BoneMap *);
class BoneMap : public BSTObjectArenaScrapAlloc {
public:
  BoneMapNode *root;
  void *extra;
  BoneMap() : root(0), extra(0) {
    BoneMapNode *node = static_cast<BoneMapNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~BoneMap() { BSTBTreePolicy_dtor_BSDismember(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
class ActorValueInfo;
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  ActorValueInfo* pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};

extern BSFixedString FixedStrings_strLimbNodeName;
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void FixRootBoneCollision(NiPointer<NiNode> &);
extern void bhkUtilFunctions_MoveCollisionToNewObject(NiAVObject *, NiAVObject *);
extern void NiAVObject_DetachFromScenegraph(NiAVObject *);
extern void AIProcess_StoreDismemberedLimbNode(AIProcess *, int, NiNode *);
namespace BSDismember {
struct FindRootFunctor {
  BoneMap &rMap;
  NiNode *pRoot;
  unsigned RootCount;
  bool Find(NiNode *p) { return DoFind(p); }

private:
  bool DoFind(NiNode *);
};
struct CloneBoneFunctor {
  BoneMap &rMap;
  const DISMEMBERMENT_CREATION_DATA &rInput;
  NiCloningProcess &rProc;
  NiNode *pRoot;
  NiNode *pHitBone;
  bool bStopCloning, bFoundHavok;
  CloneBoneFunctor(BoneMap &map, const DISMEMBERMENT_CREATION_DATA &input,
                   NiCloningProcess &proc, NiNode *root)
      : rMap(map), rInput(input), rProc(proc), pRoot(root), pHitBone(0),
        bStopCloning(false), bFoundHavok(false) {}
  NiNode *Clone() { return DoClone(rInput.spModelRoot, false, false); }

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
} // namespace BSDismember
struct CollectBones {
  BoneMap &map;
};
struct MergeBones {
  NiNode *&phitbone;
  NiPointer<NiNode> &sprootBoneParent;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(NiNode *, const MergeBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(NiNode *, const MergeBones &);
class BGSDismembermentManager {
  void MergePreviousSeveredLimbs(const DISMEMBERMENT_CREATION_DATA &,
                                 NiPointer<NiNode> &, NiPointer<NiNode> &,
                                 Actor *) throw();
};
// src: PC_PDB_2019 0x1402b0b30
void BGSDismembermentManager::MergePreviousSeveredLimbs(
    const DISMEMBERMENT_CREATION_DATA &arInput, NiPointer<NiNode> &aspLimb,
    NiPointer<NiNode> &aspPrevLimb, Actor *apActor) throw() {
  BoneMap boneMap;
  CollectBones previous = {boneMap};
  BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(aspPrevLimb.m_pObject, previous);
  CollectBones current = {boneMap};
  BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(aspLimb.m_pObject, current);
  NiCloningProcess cproc(1.0f);
  cproc.m_eCopyType = NiObjectNET::COPY_EXACT;
  BSDismember::FindRootFunctor fr = {boneMap, 0, 0};
  if (arInput.spModelRoot)
    fr.Find(arInput.spModelRoot);
  BSDismember::CloneBoneFunctor cb(boneMap, arInput, cproc, fr.pRoot);
  NiPointer<NiNode> sprootBoneParent(cb.Clone());
  NiNode *phitbone = cb.pHitBone;
  MergeBones previousBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(aspPrevLimb.m_pObject, previousBones);
  MergeBones currentBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(aspLimb.m_pObject, currentBones);
  FixRootBoneCollision(sprootBoneParent);
  NiNode *pactorRoot = apActor ? (*reinterpret_cast<ActorSceneMethods **>(apActor))
                                ->Get3D(apActor, false)
                          : 0;
  NiNode *pseveredRoot =
      static_cast<NiNode *>(BSUtilities_GetObjectByName(pactorRoot, FixedStrings_strLimbNodeName, true, true));
  NiAVObject *detached = aspLimb.m_pObject;
  while (detached->m_pkParent && detached->m_pkParent != pseveredRoot)
    detached = detached->m_pkParent;
  bhkUtilFunctions_MoveCollisionToNewObject(detached, sprootBoneParent.m_pObject);
  NiAVObject_DetachFromScenegraph(detached);
  pseveredRoot->AttachChild(sprootBoneParent.m_pObject, true);
  if (apActor && apActor->pCurrentProcess)
    AIProcess_StoreDismemberedLimbNode(apActor->pCurrentProcess, arInput.eLimb,
                  sprootBoneParent.m_pObject);
}
}   // namespace ns_BGSDismembermentManager_MergePreviousSeveredLimbs

// @f4 0x1402b0dc0  shared/tempeffects/BSDismember.cpp:1538
namespace ns_BGSDismembermentManager_DoModelSwapDismemberment {
class NiObject;
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class NiAVObject;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *m_pkParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct CollisionTreeNode {
  NiPointer<bhkNPCollisionObject> *entries[6];
  CollisionTreeNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class CollisionSet;
extern void BSTBTreePolicy_dtor_NiPointer(CollisionSet *);
class CollisionSet : public BSTObjectArenaScrapAlloc {
public:
  CollisionTreeNode *root;
  void *extra;
  CollisionSet() : root(0), extra(0) {
    CollisionTreeNode *node = static_cast<CollisionTreeNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~CollisionSet() { BSTBTreePolicy_dtor_NiPointer(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  void Set(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
class ActorValueInfo;
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  ActorValueInfo* pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};
struct BodyPartVisitor {
  const DISMEMBERMENT_CREATION_DATA &arInput;
  Actor *&pactor;
  BGSBodyPart *&pbodyPart;
};
struct CollisionVisitor {
  CollisionSet &collisionObjects;
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
  static bool GetSmartPointer(const Handle &aHandle, NiPointer<T> &out) {
    unsigned bits = aHandle.iBits;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.pObject));
      if (!(entry.iHandleEntryBits & 0x4000000) ||
          (entry.iHandleEntryBits & 0x3e00000) != age ||
          (out.m_pObject->m_uiRefCount >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.m_pObject != 0;
  }
};
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData *, int);
extern void NiNode_ForEachChild_lambda_1047db3c(NiNode *, BodyPartVisitor &);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(NiNode *, CollisionVisitor &);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &);
extern BSFixedString FixedStrings_strLimbNodeName;
class BGSDismembermentManager {
  // Q14: the cloning operation has no exception cleanup.
  NiPointer<NiNode>
  DoModelSwapDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) throw();
};

// src: PC_PDB_2019 0x1402b0dc0
NiPointer<NiNode> BGSDismembermentManager::DoModelSwapDismemberment(
    const DISMEMBERMENT_CREATION_DATA &arInput) throw() {
  CollisionSet cacheColObjSet;
  NiCloningProcess cloningProcess(1.0f);
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> actorHandle;
  actorHandle.iBits = arInput.hActor.iBits;
  NiPointer<TESObjectREFR> spactorhandle;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle,
                                                     spactorhandle);
  Actor *pactor = spactorhandle.m_pObject->cFormType == 65
                      ? static_cast<Actor *>(spactorhandle.m_pObject)
                      : 0;
  NiNode *pactorRoot =
      (*reinterpret_cast<ActorSceneMethods **>(pactor))->Get3D(pactor, false);
  BGSBodyPartData *pbodyPartData = Actor_GetBodyPartData(pactor);
  BGSBodyPart *pbodyPart = pbodyPartData ? BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(pbodyPartData, arInput.eLimb) : 0;
  if (!arInput.bExplode) {
    BodyPartVisitor visitor = {arInput, pactor, pbodyPart};
    NiNode_ForEachChild_lambda_1047db3c(pactorRoot, visitor);
  }
  NiPointer<NiNode> copy(
      arInput.spDismemberBone->Clone(cloningProcess)->IsNode());
  CollisionVisitor visitor = {cacheColObjSet};
  BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(copy.m_pObject, visitor);
  NiAVObject *pseveredRoot = BSUtilities_GetObjectByName(pactorRoot, FixedStrings_strLimbNodeName, true, true);
  if (!pseveredRoot || !pseveredRoot->IsNode()) {
    void *storage = MemoryManager::Instance().Allocate(320, 16, true);
    NiNode *node = storage ? new (storage) NiNode(0) : 0;
    NiObjectNET_SetName(node, FixedStrings_strLimbNodeName);
    pactorRoot->AttachChild(node, true);
  }
  return copy;
}
}   // namespace ns_BGSDismembermentManager_DoModelSwapDismemberment

// @f4 0x1402b1bd0  game/ai/AIProcess.h:1380
namespace ns_BSDismember_lambda_d1aa72aa_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSDismember_lambda_d1aa72aa_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_d1aa72aa_operator_call

// @f4 0x1402b1c00  game/ai/AIProcess.h:1395
namespace ns_BSDismember_lambda_8c41bdda_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSDismember_lambda_8c41bdda_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_8c41bdda_operator_call

// @f4 0x1402b1c20  shared/tempeffects/BSDismember.cpp:227
namespace ns_BSDismember_AttachSkinPart_BSGeometry {
class NiCloningProcess;

extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *self) throw();
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *self) throw();
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern const NiPoint3 NiPoint3_UNIT_ALL;
struct CloneMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  CloneMap() throw() : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
  ~CloneMap() throw() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }
};
struct ProcessedMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  ProcessedMap() throw()
      : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
  ~ProcessedMap() throw() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }
};
class NiCloningProcess {
public:
  void *pad;
  CloneMap cloneMap;
  void *pad2;
  ProcessedMap processMap;
  unsigned m_eCopyType;
  unsigned char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess() throw() : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.x = NiPoint3_UNIT_ALL.x;
    Scale.y = NiPoint3_UNIT_ALL.y;
    Scale.z = NiPoint3_UNIT_ALL.z;
  }
};

class NiNode;
class BSGeometry;
namespace BSSkin {
class Instance {
public:
  char pad00[0x10];
  NiAVObject **BoneA_pBuffer;   // 0x10
  unsigned BoneA_iAllocSize;
  unsigned pad1c;
  unsigned BoneA_iSize;   // 0x20
  char pad24[0x48 - 0x24];
  NiNode *pRootParent;   // 0x48
  Instance *MakeClone(NiCloningProcess &arProcess) throw();
};
} // namespace BSSkin

class NiNode {
public:
  struct Methods {
    void *base[58];
    void (*attachChild)(NiNode *, BSGeometry *, bool);
  } *methods;
  void AttachChild(BSGeometry *apChild, bool abFirstAvail) throw() {
    methods->attachChild(this, apChild, abFirstAvail);
  }
};

class BSGeometry {
public:
  char pad00[0x140];
  BSSkin::Instance *spSkinInstance;   // 0x140
  void SetSkinInstance(BSSkin::Instance *apSkinInstance) throw();
};

struct AttachBone {
  NiNode *&apRoot;
  BSSkin::Instance *&pskin;
  unsigned &m;
};
extern int BSDismember_lambda_95892aa1_operator_call(const AttachBone &arVisit, NiAVObject *const &apBone) throw();

namespace BSDismember {
// src: PC_PDB_2019 0x1402b1c20
void AttachSkinPart(BSGeometry *apGeom, NiNode *apRoot) {
  BSSkin::Instance *pskin = apGeom->spSkinInstance;
  if (pskin) {
    NiCloningProcess proc;
    pskin = pskin->MakeClone(proc);
    apGeom->SetSkinInstance(pskin);
    unsigned m = 0;
    const AttachBone visit = {apRoot, pskin, m};
    NiAVObject **begin = pskin->BoneA_iSize == 0 ? 0 : pskin->BoneA_pBuffer;
    NiAVObject **end = pskin->BoneA_iSize == 0 ? 0 : pskin->BoneA_pBuffer + pskin->BoneA_iSize;
    for (; begin != end; ++begin) {
      if (BSDismember_lambda_95892aa1_operator_call(visit, *begin) != 1)
        break;
    }
    pskin->pRootParent = apRoot;
    apRoot->AttachChild(apGeom, true);
  }
}
}
}   // namespace ns_BSDismember_AttachSkinPart_BSGeometry

// @f4 0x1402b1da0  shared/tempeffects/BSDismember.cpp:244
namespace ns_BSDismember_lambda_95892aa1_operator_call {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // +0x08
};

struct GeometryBase : NiRefObject {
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
};

struct RenderProperty {
    uint64_t unk00;
};

extern RenderProperty NiTransform_IDENTITY;

struct BSFlattenedBoneRef;
struct Geometry;

struct Segment {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RenderProperty property;  // +0x40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Geometry* replacement;    // +0x88
    uint64_t unk90;
    uint64_t unk98;
};

struct Geometry : GeometryBase, RenderProperty {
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
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    Segment* segments;  // +0x148

    bool BSFlattenedBoneTree_GetBoneByName(const void* key, BSFlattenedBoneRef& lookup);
};

struct BSFlattenedBoneRef {
    Geometry* spBaseObj;  // +0x00
    int32_t iBone;     // +0x08

    BSFlattenedBoneRef() : spBaseObj(0), iBone(-1) {}
    void Release()
    {
        Geometry* current = spBaseObj;
        if (current) {
            long remaining = _InterlockedDecrement(&current->refCount);
            if (remaining == 0)
                current->DeleteThis();
        }
    }

    RenderProperty* GetProperty() const
    {
        RenderProperty* property = &NiTransform_IDENTITY;
        if (spBaseObj) {
            if (iBone >= 0) {
                Segment& entry = spBaseObj->segments[iBone];
                if (entry.replacement)
                    property = entry.replacement;
                else
                    property = &entry.property;
            } else {
                property = spBaseObj;
            }
        }
        return property;
    }
};

struct NiAVObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;  // +0x10
};

struct BSSkin_Instance {
    uint64_t unk00;
    uint64_t unk08;
    Geometry** BoneA_pBuffer;        // +0x10
    uint64_t unk18;
    uint64_t unk20;
    RenderProperty** BoneTransA_pBuffer;  // +0x28

    void Set(uint32_t index, Geometry* geometry)
    {
        BoneA_pBuffer[index] = geometry;
        BoneTransA_pBuffer[index] = geometry;
    }
};

struct CollectGeometryVisitor {
    Geometry** apRoot;     // +0x00
    BSSkin_Instance** pskin;   // +0x08
    uint32_t* m;         // +0x10

    uint32_t BSDismember_lambda_95892aa1_operator_call(NiAVObject* const& item);
};

uint32_t CollectGeometryVisitor::BSDismember_lambda_95892aa1_operator_call(NiAVObject* const& apBone)
{
    NiAVObject* current = apBone;
    BSFlattenedBoneRef foundBone;
    if (current) {
        if ((*apRoot)->BSFlattenedBoneTree_GetBoneByName(&current->m_kName, foundBone)) {
            if (foundBone.iBone < 0) {
                (*pskin)->Set(*m, foundBone.spBaseObj);
            } else {
                (*pskin)->Set(*m, 0);
                (*pskin)->BoneTransA_pBuffer[*m] = foundBone.GetProperty();
            }
        } else {
            (*pskin)->Set(*m, *apRoot);
        }
    } else {
        (*pskin)->Set(*m, *apRoot);
    }
    ++*m;
    foundBone.Release();
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_95892aa1_operator_call

// @f4 0x1402b1ef0  shared/tempeffects/BSDismember.cpp:290
namespace ns_BSDismember_AttachSkinPart {
// src: PC_PDB_2019 0x1402b1ef0
// Private layouts: the shared headers do not define these game types yet.
class NiNode;

void BSTScatterTableBase_dtor_NiObject_bool_256(void* table) throw();
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* table) throw();

extern uint32_t NiObjectNET_ms_eCopyType;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;

struct ScatterTableBool {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableBool() : size(0), freeCount(0), freeIdx(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
};

struct ScatterTableObject {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableObject() : size(0), freeCount(0), freeIdx(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
};

class NiCloningProcess {
public:
	uint64_t unused;
	ScatterTableObject cloneMap;
	uint64_t unused2;
	ScatterTableBool processMap;
	uint32_t copyType;
	uint8_t characterMode;
	float scale[3];

	NiCloningProcess()
		: copyType(NiObjectNET_ms_eCopyType), characterMode(NiObjectNET_ms_cAppendCharacter) {
		scale[0] = NiPoint3_UNIT_ALL;
		scale[1] = NiPoint3_UNIT_ALL_y;
		scale[2] = NiPoint3_UNIT_ALL_z;
	}
};

class NiAVObject;

struct NiTObjectArray {
	void* vtable;
	NiAVObject** m_pBase;
	uint16_t m_usMaxSize;
	uint16_t m_usSize;
	uint16_t m_usESize;
	uint16_t m_usGrowBy;
};

class BSGeometry;

class NiAVObject {
public:
	virtual void v00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void v03();
	virtual void v04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual BSGeometry* IsGeometry() throw();
	uint64_t field08;
	uint64_t m_kName_pData;
	uint64_t m_spControllers_m_pObject;
	uint64_t pExtra;
	uint64_t m_pkParent;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	uint64_t field48;
	uint64_t field50;
	uint64_t field58;
	uint64_t field60;
	uint64_t field68;
	uint64_t field70;
	uint64_t field78;
	uint64_t field80;
	uint64_t field88;
	uint64_t field90;
	uint64_t field98;
	uint64_t fielda0;
	uint64_t fielda8;
	uint64_t fieldb0;
	uint64_t fieldb8;
	uint64_t fieldc0;
	uint64_t fieldc8;
	uint64_t fieldd0;
	uint64_t fieldd8;
	uint64_t fielde0;
	uint64_t fielde8;
	uint64_t fieldf0;
	uint64_t fieldf8;
	uint64_t m_spCollisionObject_m_pObject;
	uint64_t m_uFlags_Flags;
	uint64_t uiUserData;
	uint64_t field118;
};

class NiNode : public NiAVObject {
public:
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
	virtual void AttachChild(NiAVObject* child, bool firstAvail) throw();
	NiTObjectArray children;
};

struct BSTArray_NiAVObject_ptr {
	NiAVObject** pBuffer;
	uint32_t iAllocSize;
	uint32_t pad;
	uint32_t iSize;
	uint32_t pad2;

	NiAVObject** begin() { return pBuffer; }
	NiAVObject** end() { return pBuffer + iSize; }
};

class BSSkin {
public:
	class Instance;
};

class BSSkin::Instance {
public:
	uint64_t field00;
	uint64_t field08;
	BSTArray_NiAVObject_ptr BoneA;
	uint64_t BoneTransA_pBuffer;
	uint64_t field30;
	uint64_t field38;
	uint64_t spBoneData;
	NiNode* pRootParent;

	BSSkin::Instance* MakeClone(NiCloningProcess& process) throw();
};

class BSGeometry : public NiAVObject {
public:
	uint64_t geomField120;
	uint64_t geomField128;
	uint64_t geomField130;
	uint64_t geomField138;
	BSSkin::Instance* spSkinInstance;

	void SetSkinInstance(BSSkin::Instance* skin) throw();
};

int BSDismember_lambda_95892aa1_operator_call(void* closure, NiAVObject** bone) throw();

struct AttachClosure {
	NiNode** apRoot;
	BSSkin::Instance** pskin;
	int* m;
};

inline NiAVObject** FindFirstFailure(NiAVObject** first, NiAVObject** last, AttachClosure& closure) {
	for (; first != last; ++first) {
		if (BSDismember_lambda_95892aa1_operator_call(&closure, first) != 1)
			break;
	}
	return first;
}

// src: PC_PDB_2019 0x1402b1ef0
void AttachSkinPart(NiNode* apSource, NiNode* apParent) {
	for (unsigned int i = 0; i < apSource->children.m_usSize; i++) {
		NiAVObject* pobj = apSource->children.m_pBase[i];
		if (!pobj)
			continue;
		BSGeometry* pgeom = pobj->IsGeometry();
		if (!pgeom)
			continue;
		BSSkin::Instance* skin = pgeom->spSkinInstance;
		NiNode* parent = apParent;
		if (!skin)
			continue;
		NiCloningProcess process;
		skin = skin->MakeClone(process);
		pgeom->SetSkinInstance(skin);
		int counter = 0;
		AttachClosure closure = { &parent, &skin, &counter };
		NiAVObject** first = 0;
		NiAVObject** last;
		if (skin->BoneA.iSize)
			first = skin->BoneA.begin();
		if (!skin->BoneA.iSize)
			last = 0;
		else
			last = skin->BoneA.end();
		FindFirstFailure(first, last, closure);
		skin->pRootParent = parent;
		parent->AttachChild(pgeom, true);
		BSTScatterTableBase_dtor_NiObject_bool_256(&process.processMap);
		BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&process.cloneMap);
	}
}
}   // namespace ns_BSDismember_AttachSkinPart

// @f4 0x1402b2270  shared/tempeffects/BSDismember.cpp:337
namespace ns_BSDismember_Dismember {
struct ByteOptionCapture {
  void *arHitData;
  uint8_t *abMeatCollar;
  void *arShaderData;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(void *owner, ByteOptionCapture *capture);
// src: reasoned callback dispatch capturing a byte option by reference.
void VisitWithByteOption(void *apObject, void *arHitData, void *arShaderData, uint8_t abMeatCollar) {
  if (apObject) {
    ByteOptionCapture capture = {arHitData, &abMeatCollar, arShaderData};
    BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(apObject, &capture);
  }
}
}   // namespace ns_BSDismember_Dismember

// @f4 0x1402b22d0  shared/tempeffects/BSDismember.cpp:341
namespace ns_BSDismember_lambda_d67a0c70_operator_call {
struct Object;
struct Object2;
struct NiObject;

struct Object
{
    void* arHitData; // +0x0
    void* abMeatCollar; // +0x8
    void* arShaderData; // +0x10
};

struct Object2
{
    uint8_t pad0[0x138];
    NiObject* m138; // +0x138
};

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void* GetRTTI();
};

struct StackObj20
{
    void* abMeatCollar; // +0x0
    void* arShaderData; // +0x8
};

extern unsigned char BSLightingShaderProperty_ms_RTTI[];
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
extern unsigned char BSShaderMaterialExtraData_TagS[];
void* NiObjectNET_GetOrCreateExtraData_lambda_d9a62709(void*, void*, void*);
void* NiObjectNET_GetOrCreateExtraData_lambda_fef31736(void*, void*, void*);
void* BSDismember_BSShaderDismembermentExtraData_AddHitData(void*, void*);

int BSDismember_lambda_d67a0c70_operator_call(Object* apArg1, Object2* apGeometry)
{
    __int64 tmp;
    StackObj20 tmp2;
    void* pextra = NiObjectNET_GetOrCreateExtraData_lambda_fef31736(apGeometry, BSDismember_BSShaderDismembermentExtraData_sTag, &tmp);
    BSDismember_BSShaderDismembermentExtraData_AddHitData(pextra, apArg1->arHitData);
    void* value6 = apGeometry->m138;
    if (apGeometry->m138 != 0)
    {
        void* pprop = apGeometry->m138;
        void* result3 = apGeometry->m138->GetRTTI();
        if (result3 == BSLightingShaderProperty_ms_RTTI)
        {
            tmp2.abMeatCollar = apArg1->abMeatCollar;
            tmp2.arShaderData = apArg1->arShaderData;
            NiObjectNET_GetOrCreateExtraData_lambda_d9a62709(pprop, BSShaderMaterialExtraData_TagS, &tmp2);
        }
        value6 = pprop;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_d67a0c70_operator_call

// @f4 0x1402b2380  shared/tempeffects/BSDismember.cpp:350
namespace ns_BSDismember_lambda_d9a62709_operator_call {
struct BSDismember_lambda_d9a62709_operator_call_Material;

struct BSShaderMaterialExtraData {
    void** vtable;
    uint8_t base[0x10];
    BSDismember_lambda_d9a62709_operator_call_Material* pSecondaryMaterial;
};

struct BSDismember_lambda_d9a62709_operator_call_Source {
    uint8_t flag;
};

struct BSDismember_lambda_d9a62709_operator_call_Owner {
    BSDismember_lambda_d9a62709_operator_call_Source* abMeatCollar;
    uint8_t* arShaderData;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
BSDismember_lambda_d9a62709_operator_call_Material* BSLightingShaderMaterialDismemberment_ctor(void* memory);
void BSLightingShaderMaterialBase_LoadTextureSet(BSDismember_lambda_d9a62709_operator_call_Material* material, int first, void* value, int second);
BSShaderMaterialExtraData* NiExtraData_ctor(void* memory);
void NiExtraData_SetName(BSShaderMaterialExtraData* extra, void* name);

extern void* BSShaderMaterialExtraData_vftable[];
extern void* BSShaderMaterialExtraData_TagS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Builds a shader material from the owner's data and wraps it in a material extra-data object.
BSShaderMaterialExtraData* BSDismember_lambda_d9a62709_operator_call(BSDismember_lambda_d9a62709_operator_call_Owner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, 0);
    BSDismember_lambda_d9a62709_operator_call_Material* pmat = memory ? BSLightingShaderMaterialDismemberment_ctor(memory) : 0;
    uint8_t* data = owner->arShaderData;
    if (owner->abMeatCollar->flag) {
        data += 0x60;
    } else {
        data += 0x58;
    }
    BSLightingShaderMaterialBase_LoadTextureSet(pmat, 0, *(void**)data, 0);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSShaderMaterialExtraData* extra = (BSShaderMaterialExtraData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (extra) {
        NiExtraData_ctor(extra);
        extra->vtable = BSShaderMaterialExtraData_vftable;
        extra->pSecondaryMaterial = pmat;
        NiExtraData_SetName(extra, &BSShaderMaterialExtraData_TagS);
        return extra;
    }
    return 0;
}
}   // namespace ns_BSDismember_lambda_d9a62709_operator_call

// @f4 0x1402b24a0  shared/tempeffects/BSDismember.cpp:401
namespace ns_BSDismember_lambda_ba8e1b11_operator_call {
extern "C" bool BSDismember_FindRootFunctor_DoFind(void* a, void* b);

struct Vtbl {
    uint8_t unk00[0x20];
    void* (__fastcall* fn20)(void* self);
};

struct Obj {
    Vtbl* vtable;
};

struct Holder {
    void* __this;
    int* count;
};

extern "C" int BSDismember_lambda_ba8e1b11_operator_call(Holder* self, Obj* apChild)
{
    void* pn = apChild->vtable->fn20(apChild);
    if (pn != nullptr) {
        if (BSDismember_FindRootFunctor_DoFind(self->__this, pn)) {
            ++*self->count;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_ba8e1b11_operator_call

// @f4 0x1402b25d0  shared/tempeffects/BSDismember.cpp:739
namespace ns_RemoveCollisionFromChildren_BSDismember {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiNode;
class NiCollisionObject;
class NiTimeController;
class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: RTTI
class hknpBSWorld
{
public:
    void markForWrite();
    void unmarkForWrite();
    void unmarkForRead();
};


// src: RTTI and modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    // src: reasoned name for checked slot access
    bool TryGetAt(unsigned int index, const T*& slot) const
    {
        if (index < m_usSize)
        {
            slot = &m_pBase[index];
            return true;
        }
        return false;
    }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: PC_PDB_2019 0x1402b25d0
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1402b25d0
class bhkWorld : public NiObject
{
public:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    struct
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: reasoned from the collision traversal and its enable flag
struct CollisionEnabledVisitor
{
    bool enabled;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(NiAVObject* root, const CollisionEnabledVisitor& visitor) throw();

// src: PC_PDB_2019 0x141d8bcd0
namespace bhkUtilFunctions
{
bool RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// src: modding community
namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
};
}

// Set when the current thread can skip marking the physics world.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 0x140064d40
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        READ,
        WRITE,
        ALREADY_MARKED,
    };

    bhkAutoWorldMark(const bhkWorld* world, MarkType markType) : m_world(nullptr), m_markType(markType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            m_world = world ? world->spWorldNP.val() : nullptr;
            if (world && m_world)
            {
                m_world->markForWrite();
            }
        }
        else
        {
            m_markType = ALREADY_MARKED;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (hknpBSWorld* world = m_world)
        {
            if (m_markType == READ)
                world->unmarkForRead();
            else
                world->unmarkForWrite();
        }
    }

private:
    hknpBSWorld* m_world;
    MarkType m_markType;
};

namespace
{
// src: PC_PDB_2019 0x1402b25d0
bool RemoveCollisionFromChildren(const bhkWorld* apWorld, NiNode& arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    bool removed = false;
    if (aeLimb != BGSBodyPartDefs::LIMB_TORSO)
    {
        const auto& children = arParent.m_kChildren;
        const NiPointer<NiAVObject>* slot;
        for (unsigned int index = 0; children.TryGetAt(index, slot); ++index)
        {
            const NiPointer<NiAVObject>& child = *slot;
            if (child && child->m_spCollisionObject)
            {
                bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
                removed = true;
            }
        }

        bhkAutoWorldMark mark(apWorld, bhkAutoWorldMark::WRITE);
        BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(&arParent, CollisionEnabledVisitor());
    }
    return removed;
}
}
}   // namespace ns_RemoveCollisionFromChildren_BSDismember

// @f4 0x1402b26d0  shared/tempeffects/BSDismember.cpp:747
extern "C" {
    void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(void* param);
}

struct TargetObject {
    void* vtable;
    uint8_t unk_field_08[248];
    uint64_t m_spCollisionObject;
};

struct FlaggedObject {
    void* vtable;
    uint8_t unk_field_08[8];
    uint8_t flag_10;
};

int32_t BSDismember_lambda_ccbfbb41_operator_call(FlaggedObject* self, TargetObject* apChild) {
    if (apChild->m_spCollisionObject != 0) {
        bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(apChild);
        uint8_t* vtable_ptr = (uint8_t*)self->vtable;
        vtable_ptr[0] = 1;
    }
    return 1;
}

// @f4 0x1402b2710  shared/tempeffects/BSDismember.cpp:762
namespace ns_BSDismember_lambda_96b1420a_operator_call {
uint64_t bhkNPCollisionObject_HasInstance(uint64_t);
uint64_t bhkNPCollisionObject_GetCollisionFilterInfo(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_39)(uint64_t, uint32_t);

uint32_t BSDismember_lambda_96b1420a_operator_call(uint64_t self, uint64_t apObject)
{
    uint32_t filter;
    if (!(apObject == 0)) {
        const uint64_t callResult171 = bhkNPCollisionObject_HasInstance(apObject);
        if (!(static_cast<uint8_t>(callResult171) == 0)) {
            bhkNPCollisionObject_GetCollisionFilterInfo(apObject, reinterpret_cast<uintptr_t>(&filter));
            const uint32_t value391 = filter;
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(apObject);
            filter = (value391 | (1u << 14));
            (*reinterpret_cast<const MemberCallback_39*>(value431 + 0x180))(apObject, (value391 | (1u << 14)));
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_96b1420a_operator_call

// @f4 0x1402b2760  shared/tempeffects/BSDismember.cpp:770
namespace ns_BSDismember_lambda_96b1420a_helper_func_cdecl {
struct bhkNPCollisionObject;

struct TargetVTable {
    char pad[0x180];
    void (*applyFlags)(bhkNPCollisionObject* obj, uint32_t flags);
};

struct bhkNPCollisionObject {
    TargetVTable* vtable;
};

extern "C" bool bhkNPCollisionObject_HasInstance(bhkNPCollisionObject* obj);
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* obj, uint32_t* out);

int BSDismember_lambda_96b1420a_helper_func_cdecl(bhkNPCollisionObject* obj) {
    if (!obj) return BSVisit::Continue;
    if (!bhkNPCollisionObject_HasInstance(obj)) return BSVisit::Continue;
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(obj, &flags);
    flags |= (1u << 14);
    obj->vtable->applyFlags(obj, flags);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_96b1420a_helper_func_cdecl

// @f4 0x1402b2c50  shared/tempeffects/BSDismember.cpp:1026
namespace ns_BSDismember_lambda_452de65a_operator_call {
namespace BSVisit
{
// src: PC_PDB_2019 (BSVisit::BSVisitControl)
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1
};
}

// fBS2HkScaleSC: the game-to-Havok length scale (the shared map names it only by address)
extern const float fBS2HkScaleSC_BSDismember;


// src: reasoned layout (one dismembered piece's saved state, 0x38 bytes: position, rotation as w x y z, velocities)
struct DismemberPieceState
{
    float fPosition[3];        // 0x00
    float fRotationW;          // 0x0c
    float fRotation[3];        // 0x10
    float fLinVel[3];          // 0x1c
    float fAngVel[3];          // 0x28
    unsigned short usPad34;    // 0x34
    bool bHasVelocity;         // 0x36
};

// src: reasoned layout (the object arena's blocks of 16 entries, then the next block)
struct DismemberPieceBlock
{
    DismemberPieceState kEntries[16];
    DismemberPieceState* pNext;
};

struct BSTObjectArena_Iterator
{
    DismemberPieceState* pCurrPos;
    DismemberPieceBlock* pCurrPage;

    BSTObjectArena_Iterator& operator++()
    {
        ++pCurrPos;
        if (pCurrPos >= pCurrPage->kEntries + 16) {
            DismemberPieceState* pNext = pCurrPage->pNext;
            pCurrPage = reinterpret_cast<DismemberPieceBlock*>(pNext);
            if (pNext)
                pCurrPos = pNext;
        }
        return *this;
    }
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16
{
    uint64_t pHead;
    uint64_t ppTail;
    DismemberPieceBlock* pCurr;   // 0x10
    uint64_t pAvail;
    DismemberPieceState* pCurrAddPos;     // 0x20

    DismemberPieceState* end() const
    {
        DismemberPieceState* pResult = pCurrAddPos;
        if (pCurr && pResult >= pCurr->kEntries + 16) {
            DismemberPieceState* pNext = pCurr->pNext;
            if (pNext)
                pResult = pNext;
        }
        return pResult;
    }
};

// The functor BSDismember hands each piece's collision object to (captures by reference).
// src: PC_PDB_2019 (<lambda_452de65a62ce5b93e78b4dd5f0b60022>)
struct lambda_452de65a62ce5b93e78b4dd5f0b60022
{
    BSTObjectArena_Iterator* limbPhysicsLoadDataIter;
    bool* appliedData;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16* arLimbPhysicsLoadData;

    // The lambda's operator(); its name cannot be spelled.
    BSVisit::BSVisitControl BSDismember_lambda_452de65a_operator_call(bhkNPCollisionObject* apColObj) const;
};

// src: PC_PDB_2019 0x1402b2c50
BSVisit::BSVisitControl lambda_452de65a62ce5b93e78b4dd5f0b60022::BSDismember_lambda_452de65a_operator_call(bhkNPCollisionObject* apColObj) const
{
    const DismemberPieceState* pState = limbPhysicsLoadDataIter->pCurrPos;
    hkQuaternionf bodyRot;
    bodyRot.m_vec(0) = pState->fRotation[0];
    bodyRot.m_vec(1) = pState->fRotation[1];
    bodyRot.m_vec(2) = pState->fRotation[2];
    bodyRot.m_vec(3) = pState->fRotationW;
    bodyRot.normalize();

    pState = limbPhysicsLoadDataIter->pCurrPos;
    hkVector4f bodyPos;
    bodyPos(0) = fBS2HkScaleSC_BSDismember * pState->fPosition[0];
    bodyPos(1) = fBS2HkScaleSC_BSDismember * pState->fPosition[1];
    bodyPos(2) = fBS2HkScaleSC_BSDismember * pState->fPosition[2];
    bodyPos(3) = 0.0f;
    hkTransformf transf;
    transf.setTranslation(bodyPos);
    transf.setRotation(bodyRot);
    apColObj->SetTransform(transf);

    hkVector4f linVel = hkVector4f::getZero();
    hkVector4f angVel = hkVector4f::getZero();
    pState = limbPhysicsLoadDataIter->pCurrPos;
    if (pState->bHasVelocity) {
        linVel(0) = fBS2HkScaleSC_BSDismember * pState->fLinVel[0];
        linVel(1) = fBS2HkScaleSC_BSDismember * pState->fLinVel[1];
        linVel(2) = fBS2HkScaleSC_BSDismember * pState->fLinVel[2];
        linVel(3) = 0.0f;
        pState = limbPhysicsLoadDataIter->pCurrPos;
        angVel(0) = fBS2HkScaleSC_BSDismember * pState->fAngVel[0];
        angVel(1) = fBS2HkScaleSC_BSDismember * pState->fAngVel[1];
        angVel(2) = fBS2HkScaleSC_BSDismember * pState->fAngVel[2];
        angVel(3) = 0.0f;
    }
    apColObj->SetVelocity(linVel, angVel);

    *appliedData = true;
    ++*limbPhysicsLoadDataIter;
    // Stop once every piece has had its state applied.
    return limbPhysicsLoadDataIter->pCurrPos == arLimbPhysicsLoadData->end() ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace ns_BSDismember_lambda_452de65a_operator_call

// @f4 0x1402b2e40  shared/tempeffects/BSDismember.cpp:1065
namespace ns_FinalizeDismembermentForActor {

// src: reasoned; the reference object the handle lookup returns.
struct TESObjectREFR
{
    char unk00[0x20];
    HandleRefObject handleRef; // 0x20
};

// src: reasoned; one entry of the visited list, its visit virtual is at vtable +0x168.
struct NiAVObject
{
    virtual void unk000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk018();
    virtual void unk020();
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
    virtual void Visit(void* argument);   // 0x168
};

// src: reasoned; 16 visited entries per block, the next block follows them.
struct BSTObjectArena_Page
{
    NiAVObject* cBuffer[16];      // 0x00
    BSTObjectArena_Page* pNext;        // 0x80
};

// src: reasoned; a block chain with a running cursor and the number of entries left to visit.
struct VisitedList
{
    BSTObjectArena_Page* firstBlock;  // 0x00
    char unk08[0x20];
    NiAVObject** cursor;          // 0x28
    uint32_t count;            // 0x30
};

// src: reasoned; the list of references to notify, its count at 0x30.
struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16
{
    void* pHead;               // 0x00
    char unk08[0x08];
    void* pCurr;               // 0x10
    char unk18[0x08];
    void* pCurrAddPos;               // 0x20
    void* pCurrHeadPos;               // 0x28
    uint32_t Size;            // 0x30
};

// src: reasoned; the object that owns both lists.
struct FinalizeDismembermentData
{
    char unk00[0x38];
    VisitedList UncullObjects;       // 0x38
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16 CachedHavokPhysicsSaveLoadData;  // 0x70
};

void BSTObjectArena_ForEach_lambda_e8687ea8(VisitedList* list, uint32_t** handle);
void ApplyCachedHavokPhysicsLoadData(TESObjectREFR* reference, BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16* list);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, TESObjectREFR** reference);

void FinalizeDismembermentForActor(uint32_t* ahActor, FinalizeDismembermentData* owner)
{
    if (owner == 0)
        return;

    uint32_t* visitHandle = ahActor;
    BSTObjectArena_ForEach_lambda_e8687ea8(reinterpret_cast<VisitedList*>(owner), &visitHandle);

    BSTObjectArena_Page* block = owner->UncullObjects.firstBlock;
    uint32_t remaining = owner->UncullObjects.count;
    NiAVObject** cursor = owner->UncullObjects.cursor;
    NiAVObject** blockEnd = block->cBuffer + 16;
    while (remaining != 0) {
        NiAVObject* visited = *cursor;
        remaining--;
        visited->Visit(0);
        cursor++;
        if (cursor >= blockEnd) {
            block = block->pNext;
            if (block != 0) {
                cursor = block->cBuffer;
                blockEnd = block->cBuffer + 16;
            }
        }
    }

    if (owner->CachedHavokPhysicsSaveLoadData.Size != 0) {
        TESObjectREFR* reference = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahActor, &reference);
        TESObjectREFR* found = reference;
        if (found != 0) {
            ApplyCachedHavokPhysicsLoadData(found, &owner->CachedHavokPhysicsSaveLoadData);
            HandleRefObject* object = &found->handleRef;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_FinalizeDismembermentForActor

// @f4 0x1402b2f60  shared/tempeffects/BSDismember.cpp:1069
namespace ns_BSDismember_lambda_e8687ea8_operator_call {

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct BSTTuple_NiPointer_NiAVObject_bool
{
    void* First;   // 0x00
    bool Second;          // 0x08
};

class Lambda
{
public:
    unsigned int* ahActor;   // 0x00
    int operator()(BSTTuple_NiPointer_NiAVObject_bool& aDetachObj) const;
};

extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(void* sceneGraph, void* lambda);
extern "C" void TaskQueueInterface_QueueBiped3DDetach(void* queue, const RefHandle* handle, void* obj, bool flag);
class TaskQueueInterface;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

int Lambda::operator()(BSTTuple_NiPointer_NiAVObject_bool& aDetachObj) const
{
    {
        bool flag;
        memset(&flag, 0, sizeof(flag));
        BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(aDetachObj.First, &flag);
    }
    {
        RefHandle handle;
        handle.m_handle.m_handle = *ahActor;
        TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &handle, aDetachObj.First, aDetachObj.Second);
    }
    return 1;
}
}   // namespace ns_BSDismember_lambda_e8687ea8_operator_call

// @f4 0x1402b2fc0  shared/tempeffects/BSDismember.cpp:1091
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void SetAppCulled(unsigned int);
};

unsigned int BSDismember_lambda_ba99fd58_operator_call(void*, Arg1* apArg1)
{
	apArg1->SetAppCulled(0);
	return 1;
}

// @f4 0x1402b2ff0  shared/tempeffects/BSDismember.cpp:1094


unsigned int BSDismember_lambda_ba99fd58_helper_func_cdecl(NiAVObject* apThis)
{
	apThis->SetAppCulled(0);
	return 1;
}

// @f4 0x1402b3020  shared/tempeffects/BSDismember.cpp:1072
namespace ns_BSDismember_lambda_a2c6cc6d_operator_call {
void* NiObjectNET_GetExtraData(void* object, const void* typeInfo);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(void* owner, uint32_t index);
extern uint8_t BSDismembermentExtraData_sTag;

int BSDismember_lambda_a2c6cc6d_operator_call(void* unused, void* apGeometry)
{
    void* pdismembermentExtra = 0;
    if (apGeometry != 0) {
        pdismembermentExtra = NiObjectNET_GetExtraData(apGeometry, &BSDismembermentExtraData_sTag);
        if (pdismembermentExtra != 0) {
            for (uint32_t i = 0; i < 16; i++) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(pdismembermentExtra, i);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_a2c6cc6d_operator_call

// @f4 0x1402b3090  shared/tempeffects/BSDismember.cpp:1072
struct ExtraKey;
extern ExtraKey BSDismembermentExtraData_sTag;

struct ExtraBlock;
ExtraBlock* NiObjectNET_GetExtraData(void* object, const ExtraKey* key);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(ExtraBlock* block, uint32_t slot);

// Resets all 16 slots of the object's extra block, if it has one.
uint32_t BSDismember_lambda_a2c6cc6d_helper_func_cdecl(void* apGeometry) {
    if (apGeometry) {
        ExtraBlock* block = NiObjectNET_GetExtraData(apGeometry, &BSDismembermentExtraData_sTag);
        if (block) {
            for (uint32_t i = 0; i < 16; ++i) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(block, i);
            }
        }
    }
    return 0;
}

// @f4 0x1402b3120  shared/tempeffects/BSDismember.cpp:1185
namespace ns_BSDismember_lambda_2c9595df_operator_call {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Object;
void FinalizeDismembermentForActor(uint32_t* key, Object* object);
void FinalizeDismembermentData_dtor(Object* object);

struct Object
{
    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

int BSDismember_lambda_2c9595df_operator_call(void* unused, layout::BSPointerHandle_TESObjectREFR* ahActor, Object* apFinalizeData)
{
    uint32_t copy = ahActor->iBits;
    FinalizeDismembermentForActor(&copy, apFinalizeData);
    if (apFinalizeData)
    {
        FinalizeDismembermentData_dtor(apFinalizeData);
        Object::operator delete(apFinalizeData);
    }
    return true;
}
}   // namespace ns_BSDismember_lambda_2c9595df_operator_call

// @f4 0x1402b31a0  shared/tempeffects/BSDismember.cpp:1210
namespace ns_BSDismember_lambda_c90618e4_operator_call {
struct lambda_c90618e4 { unsigned int* fencePending; };   // the members used here

uint64_t BSGraphics_Renderer_IsBufferWritePending(uint64_t, layout::BSGraphics_StructuredBuffer*);

extern unsigned char BSGraphics_gRenderer[];

bool BSDismember_lambda_c90618e4_operator_call(lambda_c90618e4* self, layout::BSDismember_DismemberCSData* apDismemberComputeData)
{
    layout::BSGraphics_StructuredBuffer* value1 = apDismemberComputeData->pOutputStructuredBuffer;
    const uint64_t callResult1 = BSGraphics_Renderer_IsBufferWritePending(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value1);
    const uint64_t value3 = reinterpret_cast<uint64_t>(self->fencePending);
    *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(static_cast<uint8_t>(callResult1));
    const uint64_t value5 = reinterpret_cast<uint64_t>(self->fencePending);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    return value6 == 0;
}
}   // namespace ns_BSDismember_lambda_c90618e4_operator_call

// @f4 0x1402b3200  shared/tempeffects/BSDismember.cpp:1308
namespace ns_BSDismember_lambda_ec2ceb63_operator_call {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* key);
extern "C" void* BSDismembermentLimbExtraData_sTag;

struct Cls {
    void** sppreviousLimbReplacement;
    uint8_t* arInput;
};

struct Inner {
    uint8_t unk00[0x8c];
    uint32_t unk8c;
};

struct Found {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" int BSDismember_lambda_ec2ceb63_operator_call(Cls* self, void* apChild)
{
    void* pextra = NiObjectNET_GetExtraData(apChild, &BSDismembermentLimbExtraData_sTag);
    if (pextra != nullptr) {
        Inner* inner = reinterpret_cast<Inner*>(self->arInput);
        if (reinterpret_cast<Found*>(pextra)->unk18 == inner->unk8c) {
            void* newPtr = reinterpret_cast<NiObject*>(apChild)->IsNode();
            void** slot = self->sppreviousLimbReplacement;
            void* oldPtr = *slot;
            if (oldPtr != newPtr) {
                if (newPtr != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted*>(newPtr)->refCount);
                }
                *slot = newPtr;
                if (oldPtr != nullptr) {
                    reinterpret_cast<NiRefObject*>(oldPtr)->DecRefCount();
                }
            }
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_ec2ceb63_operator_call

// @f4 0x1402b3290  shared/tempeffects/BSDismember.cpp:1401
namespace ns_BSDismember_lambda_1d4dc538_operator_call {
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* self);
extern "C" void BSDismember_DismemberCSData_DeleteBuffers(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSDismember_DismemberCSData {
    uint8_t unk00[0x1f0];
    void* pOriginalTri;
};

extern "C" int BSDismember_lambda_1d4dc538_operator_call(void* self, BSDismember_DismemberCSData* apDismemberComputeData)
{
    BSDismember_DismemberCSData_ClearBuffers(apDismemberComputeData);
    BSDismember_DismemberCSData_DeleteBuffers(apDismemberComputeData);

    void* p = apDismemberComputeData->pOriginalTri;
    if (p != nullptr) {
        apDismemberComputeData->pOriginalTri = nullptr;
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(p) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(p);
        }
    }

    void* q = apDismemberComputeData->pOriginalTri;
    if (q != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(q) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(q);
        }
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apDismemberComputeData, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_1d4dc538_operator_call

// @f4 0x1402b3360  shared/tempeffects/BSDismember.cpp:1432
namespace ns_BSDismember_lambda_c4d368fb_operator_call {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item;
struct Inner
{
    void* boneMap;
};
extern "C" int BSDismember_lambda_b5afb8ab_operator_call(Inner* self, Item** apItem);
struct BSSkin_Instance
{
    uint8_t pad[0x10];
    Item** BoneA_pBuffer;
    uint8_t pad2[8];
    uint32_t BoneA_iSize;
};
struct Geometry
{
    uint8_t pad[0x140];
    BSSkin_Instance* spSkinInstance;
};
struct Outer
{
    void* boneMap;
};
int BSDismember_lambda_c4d368fb_operator_call(Outer* self, Geometry* apGeoemtry)
{
    BSSkin_Instance* skin = apGeoemtry->spSkinInstance;
    if (skin) {
        Inner fn = { self->boneMap };
        Item** it = skin->BoneA_iSize == 0 ? 0 : skin->BoneA_pBuffer;
        Item** e = skin->BoneA_iSize == 0 ? 0 : skin->BoneA_pBuffer + skin->BoneA_iSize;
        for (; it != e; ++it) {
            if (BSDismember_lambda_b5afb8ab_operator_call(&fn, it) != 1)
                break;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_c4d368fb_operator_call

// @f4 0x1402b33f0  shared/tempeffects/BSDismember.cpp:1449
namespace ns_BSDismember_lambda_ecf340cc_operator_call {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item;
struct Inner
{
    void* boneMap;
};
extern "C" int BSDismember_lambda_da660c44_operator_call(Inner* self, Item** apItem);
struct BSSkin_Instance
{
    uint8_t pad[0x10];
    Item** BoneA_pBuffer;
    uint8_t pad2[8];
    uint32_t BoneA_iSize;
};
struct Geometry
{
    uint8_t pad[0x140];
    BSSkin_Instance* spSkinInstance;
};
struct Outer
{
    void* boneMap;
};
int BSDismember_lambda_ecf340cc_operator_call(Outer* self, Geometry* apGeoemtry)
{
    BSSkin_Instance* skin = apGeoemtry->spSkinInstance;
    if (skin) {
        Inner fn = { self->boneMap };
        Item** it = skin->BoneA_iSize == 0 ? 0 : skin->BoneA_pBuffer;
        Item** e = skin->BoneA_iSize == 0 ? 0 : skin->BoneA_pBuffer + skin->BoneA_iSize;
        for (; it != e; ++it) {
            if (BSDismember_lambda_da660c44_operator_call(&fn, it) != 1)
                break;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_ecf340cc_operator_call

// @f4 0x1402b3490  shared/tempeffects/BSDismember.cpp:1486
namespace ns_BSDismember_lambda_d62e5c9d_operator_call {
struct SceneObject;
struct SceneAttachment;
struct AttachmentEntry;
struct AttachmentValue;
struct ObjectUpdate;

struct AttachmentList
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    AttachmentEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};


extern FixedString BSDismember_BSShaderDismembermentExtraData_sTag;

AttachmentList* NiObjectNET_GetExtraData(SceneObject* object, const FixedString& name);
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(AttachmentList* list, uint32_t index, AttachmentValue* value);
void BSDismember_AttachSkinPart(SceneObject* object, ObjectUpdate* update);

struct ObjectAttachmentVisitor
{
    AttachmentValue* const* phitbone;
    ObjectUpdate* const* sprootBoneParent;

    uint32_t BSDismember_lambda_d62e5c9d_operator_call(SceneObject* object) const;
};

uint32_t ObjectAttachmentVisitor::BSDismember_lambda_d62e5c9d_operator_call(SceneObject* apGeoemtry) const
{
    AttachmentList* pextra = NiObjectNET_GetExtraData(apGeoemtry, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (pextra && pextra->count > 0)
    {
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(pextra, 0, *phitbone);
    }

    BSDismember_AttachSkinPart(apGeoemtry, *sprootBoneParent);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_d62e5c9d_operator_call

// @f4 0x1402b3510  shared/tempeffects/BSDismember.cpp:1498
namespace ns_BSDismember_lambda_4d6011ae_operator_call {
// One geometry of a dismemberment pass together with the skin part it belongs to.
// src: reasoned
struct DismemberGeometryPair {
    void* phitbone;  // 0
    void* sprootBoneParent;  // 8
};

// BSDismember::BSShaderDismembermentExtraData: the hit blades of a severed shape.
// src: PDB 1.10.155
struct BSShaderDismembermentExtraData : NiExtraData {
    void* kHitData;             // 0x18, heap block
    uint32_t kHitDataCapacity;  // 0x20
    uint32_t pad24;             // 0x24
    uint32_t kHitDataSize;      // 0x28
    bool bSeveredLimb;          // 0x2C
};

extern const unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* NiObjectNET_GetExtraData(void* object, const void* tag);
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(void* extraData, uint32_t index, void* bone);
void BSDismember_AttachSkinPart(void* geometry, void* skinPart);

int BSDismember_lambda_4d6011ae_operator_call(DismemberGeometryPair* pair, void* apGeoemtry)
{
    BSShaderDismembermentExtraData* pextra =
        (BSShaderDismembermentExtraData*)NiObjectNET_GetExtraData(apGeoemtry, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (pextra != nullptr && pextra->kHitDataSize > 0)
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(pextra, 0, *(void**)pair->phitbone);
    BSDismember_AttachSkinPart(apGeoemtry, *(void**)pair->sprootBoneParent);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_4d6011ae_operator_call

// @f4 0x1402b3580  shared/tempeffects/BSDismember.cpp:1437
namespace ns_BSDismember_lambda_b5afb8ab_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* boneMap;
    int BSDismember_lambda_b5afb8ab_operator_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t uiActiveEntry;
    int uiAllocatedSize;
    void* pRoot;
    Object5* pAvailNodes;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect
{
    void* rHandler;
    int uiUniqueKey;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_dtor(void*);

int Object2::BSDismember_lambda_b5afb8ab_operator_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        BSTBTreePolicy_PreviousValueInvokedDetect tmp5;
        Object4* value2 = this->boneMap;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->pRoot == 0)
        {
            Object6* value6;
            if (value2->pAvailNodes != nullptr)
            {
                void* value4;
                value4 = value2->pAvailNodes;
                (&value2->pAvailNodes)[0] = (Object5*)value2->pAvailNodes->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->uiAllocatedSize)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->pRoot)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor_char(&tmp2, 0);
        void* value8;
        value8 = value2->pRoot;
        tmp5.rHandler = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.uiUniqueKey = 1;
        BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->pAvailNodes != 0)
            {
                void* value10 = value2->pAvailNodes;
                (&value2->pAvailNodes)[0] = (Object5*)value2->pAvailNodes->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->uiAllocatedSize)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_2(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->pRoot)[0] = value14;
        }
        auto t1 = tmp5.uiUniqueKey;
        (&value2->uiActiveEntry)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_b5afb8ab_operator_call

// @f4 0x1402b36f0  shared/tempeffects/BSDismember.cpp:1454
namespace ns_BSDismember_lambda_da660c44_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* boneMap;
    int BSDismember_lambda_da660c44_operator_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t uiActiveEntry;
    int uiAllocatedSize;
    void* pRoot;
    Object5* pAvailNodes;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect
{
    void* rHandler;
    int uiUniqueKey;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_dtor(void*);

int Object2::BSDismember_lambda_da660c44_operator_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        BSTBTreePolicy_PreviousValueInvokedDetect tmp5;
        Object4* value2 = this->boneMap;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->pRoot == 0)
        {
            Object6* value6;
            if (value2->pAvailNodes != nullptr)
            {
                void* value4;
                value4 = value2->pAvailNodes;
                (&value2->pAvailNodes)[0] = (Object5*)value2->pAvailNodes->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->uiAllocatedSize)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->pRoot)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor_char(&tmp2, 0);
        void* value8;
        value8 = value2->pRoot;
        tmp5.rHandler = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.uiUniqueKey = 1;
        BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->pAvailNodes != 0)
            {
                void* value10 = value2->pAvailNodes;
                (&value2->pAvailNodes)[0] = (Object5*)value2->pAvailNodes->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->uiAllocatedSize)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_2(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->pRoot)[0] = value14;
        }
        auto t1 = tmp5.uiUniqueKey;
        (&value2->uiActiveEntry)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_da660c44_operator_call

// @f4 0x1402b3870  shared/tempeffects/BSDismember.cpp:1552
namespace ns_BSDismember_lambda_1047db3c_operator_call {
extern unsigned char BSFlattenedBoneTree_ms_RTTI[];
void BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(__int64, __int64);
unsigned char Actor_IsSkinnedToLimb(__int64, __int64, int);

struct FilterFlag
{
    uint8_t value;
};

int BSDismember_lambda_1047db3c_operator_call(__int64 arg1, __int64 pobj)
{
    __int64 vtable;
    __int64 target;
    __int64 self;
    __int64 obj;
    __int64 virtualResult;
    __int64 tagAddress;
    __int64 field10;
    __int64 targetCopy;
    __int64 limbNode;
    __int64 field8;
    unsigned int limbIndex;
    __int64 actor;
    unsigned char skinned;
    __int64 flagAddress;
    __int64 targetForCall;
    FilterFlag flag;
    unsigned int result;

    vtable = *(__int64*)arg1;
    target = pobj;
    self = arg1;
    if (pobj != *(__int64*)(vtable + 80)) {
        if (pobj != 0) {
            obj = pobj;
            virtualResult = (__int64)((NiAVObject *)obj)->GetRTTI();
            tagAddress = (__int64)BSFlattenedBoneTree_ms_RTTI;
            if (virtualResult == tagAddress) goto done;
        }
        field10 = *(__int64*)(self + 16);
        targetCopy = target;
        limbNode = *(__int64*)field10;
        field8 = *(__int64*)(self + 8);
        limbIndex = *(unsigned char*)(limbNode + 288);
        actor = *(__int64*)field8;
        skinned = (unsigned char)Actor_IsSkinnedToLimb(actor, targetCopy, (int)limbIndex);
        if (skinned != 0) {
            flagAddress = (__int64)&flag;
            targetForCall = target;
            flag = FilterFlag();
            BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(targetForCall, flagAddress);
        }
    }
done:
    result = 1;
    return (int)result;
}
}   // namespace ns_BSDismember_lambda_1047db3c_operator_call

// @f4 0x1402b3900  shared/tempeffects/BSDismember.cpp:1580
namespace ns_BSDismember_lambda_0f436a40_operator_call {
struct Node;
struct BSTBTree   // the members used here
{
    char pad00[0x8];
    unsigned int uiActiveEntry;   // 0x08
    unsigned int uiAllocatedSize;   // 0x0c
    Node* pRoot;   // 0x10
    Node* pAvailNodes;   // 0x18
};
struct BSTScrapSet { BSTBTree Map; };   // the members used here
struct lambda_0f436a40 { BSTScrapSet* cacheColObjSet; };   // the members used here

struct Frame {
    __int64 pad0[3]; // +0x0
    volatile int count; // +0x18
};
struct NiRefObject {
    virtual void s0();
    virtual void DeleteThis();
};
struct vc1 {
    virtual void s0();
    virtual void DeleteThis();
};

void BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_PreviousValueInvokedDetect(__int64, __int64, __int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 BSTObjectArenaScrapAlloc_Allocate(__int64, int);

int BSDismember_lambda_0f436a40_operator_call(lambda_0f436a40* self, bhkNPCollisionObject* apColObj)
{
    Frame lframe;
    __int64 v_lh3;
    BSTScrapSet* v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    BSTScrapSet* v1009;
    __int64 allocate;
    Node* v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    Node* v1030;
    BSTScrapSet* v1031;
    int v_lh1;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    BSTScrapSet* v1048;
    __int64 allocate2;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int count2;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1096;
    char v_lh0;
    __int64 t2;
    int t4;
    __int64 t22;
    int t24;
    __int64 t26;
    int t28;
    __int64 t32;
    int t34;
    v_lh3 = (__int64)((__int64)(apColObj));
    if ((__int64)(apColObj) != (__int64)0) {
        t2 = (__int64)((__int64)&apColObj->m_uiRefCount);
        t4 = (int)_InterlockedIncrement((long*)(t2));
    }
    v1004 = self->cacheColObjSet;
    v1005 = (unsigned int)((unsigned int)0);
    if ((__int64)v1004->Map.pRoot == v1005) {
        v1006 = (__int64)(v1004->Map.pAvailNodes);
        if (v1006 != (__int64)0) {
            v1007 = (__int64)(*(__int64*)((char*)(v1006) + 48));
            v1004->Map.pAvailNodes = reinterpret_cast<Node*>((__int64)(v1007));
        } else {
            v1008 = (unsigned int)((int)128);
            v1009 = v1004;
            allocate = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1009), (int)((int)(v1008)));
            v1004->Map.uiAllocatedSize += (int)6;
            v1006 = (__int64)(allocate);
        }
        *(int*)((char*)(v1006) + 104) = (int)((unsigned int)(v1005));
        v1004->Map.pRoot = reinterpret_cast<Node*>((__int64)(v1006));
        *(__int64*)((char*)(v1006) + 48) = (__int64)(v1005);
    }
    v1023 = v1004->Map.pRoot;
    v1024 = (__int64)((__int64)&v_lh0);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1024);
    v1025 = (__int64)((__int64)&lframe + (__int64)16);
    v1026 = (__int64)((__int64)&lframe);
    v1027 = (__int64)((__int64)&v_lh3);
    v1028 = (__int64)((__int64)&v_lh1);
    v1029 = (__int64)((__int64)&v_lh3);
    v1030 = v1023;
    v1031 = v1004;
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1005);
    v_lh1 = (int)((unsigned int)(v1005));
    *(int*)((char*)((__int64)&lframe) + 24) = (int)((int)1);
    BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_PreviousValueInvokedDetect((__int64)(v1031), (__int64)(v1030), (__int64)(v1028), (__int64)(v1026), (__int64)(v1029), (__int64)(v1027), (__int64)(v1025), (unsigned char)((unsigned char)(v1005)));
    if (v_lh1 != (int)((unsigned int)(v1005))) {
        v1045 = (__int64)(v1004->Map.pAvailNodes);
        if (v1045 != (__int64)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1045) + 48));
            v1004->Map.pAvailNodes = reinterpret_cast<Node*>((__int64)(v1046));
        } else {
            v1047 = (unsigned int)((int)128);
            v1048 = v1004;
            allocate2 = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1048), (int)((int)(v1047)));
            v1004->Map.uiAllocatedSize += (int)6;
            v1045 = (__int64)(allocate2);
        }
        *(int*)((char*)(v1045) + 104) = (int)((int)1);
        *(__int64*)((char*)(v1045) + 48) = (__int64)(v1023);
        v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        *(__int64*)((char*)(v1045)) = (__int64)(v1062);
        v1063 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        if (v1063 != (__int64)0) {
            t22 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t24 = (int)_InterlockedIncrement((long*)(t22));
        }
        *(__int64*)((char*)(v1045)) = (__int64)(v1063);
        v1064 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
        *(__int64*)((char*)(v1045) + 56) = (__int64)(v1064);
        v1004->Map.pRoot = reinterpret_cast<Node*>((__int64)(v1045));
    }
    count2 = (unsigned int)(lframe.count);
    v1066 = (((__int64*)&lframe)[0]);
    v1004->Map.uiActiveEntry += (int)(count2);
    if (v1066 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1067 = (__int64)(*(__int64*)((char*)(v1066)));
            ((NiRefObject*)(v1066))->DeleteThis();
        }
    }
    v1081 = (__int64)(v_lh3);
    if (v1081 != (__int64)0) {
        t32 = (__int64)((__int64)&*(int*)((char*)(v1081) + 8));
        t34 = (int)_InterlockedDecrement((long*)(t32));
        if (t34 == (int)0) {
            v1082 = (__int64)(*(__int64*)((char*)(v1081)));
            ((vc1*)(v1081))->DeleteThis();
        }
    }
    v1096 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1096));
}
}   // namespace ns_BSDismember_lambda_0f436a40_operator_call

// @f4 0x1402b3a70  shared/tempeffects/BSDismember.cpp:1560
namespace ns_BSDismember_lambda_e74b430e_operator_call {
struct Context;
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct BSGeometry {
    char unknown000[0x140];
    Part* spSkinInstance;
};

// Handles the owner's part, if any; continues with 0.
int BSDismember_lambda_e74b430e_operator_call(Context* context, BSGeometry* apGeometry)
{
    if (apGeometry->spSkinInstance)
        BSSkin_Instance_MakeBonesReal(apGeometry->spSkinInstance);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_e74b430e_operator_call

// @f4 0x1402b3aa0  shared/tempeffects/BSDismember.cpp:1560
namespace ns_BSDismember_lambda_e74b430e_helper_func_cdecl {
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct BSGeometry {
    char unknown000[0x140];
    Part* spSkinInstance;

    int BSDismember_lambda_e74b430e_helper_func_cdecl();
};

// Handles the part, if any.
int BSGeometry::BSDismember_lambda_e74b430e_helper_func_cdecl()
{
    if (spSkinInstance)
        BSSkin_Instance_MakeBonesReal(spSkinInstance);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_e74b430e_helper_func_cdecl

// @f4 0x1402b3d10  shared/tempeffects/BSDismember.cpp:1723
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BSDismember_lambda_566f5ad3_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal =
      _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

struct NamedSceneObject {
  char objectData[0x10];
  BSFixedString name;
};
struct ObjectReference {
  char formData[0x50];
  NamedSceneObject *object;
};
struct BSSkin_BoundTransform {
  char Bound[0x10];
  NiTransform Transform;
};
struct BSSkin_BoneData {
  char header[0x10];
  BSSkin_BoundTransform *DataA_pBuffer;
};
namespace BSSkin {
struct Instance {
  char header[0x40];
  BSSkin_BoneData *spBoneData;
  char state[0x18];
  NiTransform kPivotOriginOffset;
};
} // namespace BSSkin
struct BSGeometry {
  char geometryData[0x140];
  BSSkin::Instance *skinInstance;
};
struct TransformQuery {
  ObjectReference *target;
  NiTransform *result;
  bool *adjusted;
};
extern unsigned BSDismember_FindSkinnedBoneIndex(BSSkin::Instance *, const BSFixedString &);

unsigned BSDismember_lambda_566f5ad3_operator_call(const TransformQuery &query,
                       BSGeometry *const &arShape) {
  BSSkin::Instance *pskin = arShape->skinInstance;
  const unsigned index = BSDismember_FindSkinnedBoneIndex(pskin, query.target->object->name);
  if (index != ~0u) {
    *query.result = pskin->spBoneData->DataA_pBuffer[index].Transform;
    NiTransform pivotoffset;
    {
      NiTransform invpivotoffset;
      invpivotoffset.m_fScale = 1.f;
      pivotoffset = pskin->kPivotOriginOffset;
      if (!pivotoffset.IsIdentity()) {
        InvertTransform(invpivotoffset, TransposePairs::Load(pivotoffset));
        *query.result = *query.result * invpivotoffset;
        *query.adjusted = true;
        return BSContainer::Stop;
      }
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_566f5ad3_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1402b4090  shared/tempeffects/BSDismember.cpp:1932
namespace ns_BSDismember_lambda_9eb2dc37_operator_call {
struct Object;
struct Object2;
struct BGSDismembermentManager_DismemberState;
struct Object4;
struct NiNode;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* bfoundValidOffset;
    uint8_t pad8[0x8];
    BGSDismembermentManager_DismemberState* arInput;
    void* shapeA;
    void* fcurrOffset;
};

struct Object2
{
    unsigned char m0;
};

struct BGSDismembermentManager_DismemberState
{
    uint8_t pad0[0x40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreationData_hActor;
    uint8_t pad44[0xc];
    NiNode* CreationData_spDismemberBone;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m_uiRefCount;
};

struct NiNode
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0x4];
    void* m_kName;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

struct StackObj28
{
    void* arInput;
    void* apBone;
    void* aOffset;
    void* flastdiff;
    void* returnValue;
};

extern "C" void* BSDismember_GetReferencePoseForBone_Actor(void*, void*, void*);
extern "C" void* BSTArray_ForEach_lambda_49bfad98(void*, void*);

int BSDismember_lambda_9eb2dc37_operator_call(Object* apArg1, Object4* apArg2)
{
    StackObj28 tmp;
    void* tmp2;
    float tmp3;
    unsigned char tmp4;
    tmp.arInput = apArg1->arInput;
    tmp3 = FLT_MAX;
    tmp.apBone = &tmp2;
    void* value = apArg1->shapeA;
    tmp.aOffset = apArg1->fcurrOffset;
    tmp2 = apArg2;
    tmp.flastdiff = &tmp3;
    tmp.returnValue = &tmp4;
    tmp4 = 0;
    BSTArray_ForEach_lambda_49bfad98(value, &tmp);
    apArg1->bfoundValidOffset->m0 = tmp4;
    if (apArg1->bfoundValidOffset->m0 != 0)
    {
        if (apArg1->arInput->CreationData_spDismemberBone != (void*)apArg2)
        {
            BGSDismembermentManager_DismemberState* value6 = apArg1->arInput;
            NiNode* value7 = apArg1->arInput->CreationData_spDismemberBone;
            if (apArg2 != 0)
            {
                void* value4 = apArg1->arInput;
                void* value5 = apArg1->arInput->CreationData_spDismemberBone;
                _InterlockedIncrement((long*)&apArg2->m_uiRefCount);
                value6 = (BGSDismembermentManager_DismemberState*)value4;
                value7 = (NiNode*)value5;
            }
            value6->CreationData_spDismemberBone = (NiNode*)apArg2;
            if (value7 != 0)
            {
                if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
                {
                    value7->DeleteThis();
                }
            }
        }
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorHandle = apArg1->arInput->CreationData_hActor;
        NiPointer<TESObjectREFR> spactorhandle;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorHandle, spactorhandle);
        BSDismember_GetReferencePoseForBone_Actor((spactorhandle->cFormType == ACHR_ID ? spactorhandle.m_pObject : 0), &apArg1->arInput->CreationData_spDismemberBone->m_kName, apArg1->arInput);
        BSHandleRefObject* sub = spactorhandle.m_pObject;
        sub->DecRefCount();
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_9eb2dc37_operator_call

// @f4 0x1402b4a20  shared/tempeffects/BSDismember.cpp:2209
namespace ns_BSDismember_lambda_18a1f8d4_operator_call {
struct DismemberState { DISMEMBERMENT_CREATION_DATA CreationData; };   // the members used here
struct lambda_18a1f8d4 { unsigned int* intersectedSubSegment; DismemberState* arInput; };   // the members used here

extern "C" unsigned char BSGraphics_gRenderer[];

extern "C" void BSGraphics_Renderer_ReadBackStructuredBuffer(void* __restrict a, void* b, void* c, uint32_t d, uint32_t e);
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* __restrict p);
extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* p, uint32_t a);
extern "C" void BSGeometrySegmentData_DisableSegment(void* p, uint32_t a, uint32_t b, bool c);

int BSDismember_lambda_18a1f8d4_operator_call(lambda_18a1f8d4* self, layout::BSDismember_DismemberCSData* apDismemberComputeData)
{
    int ret_p2;
    uint32_t n;
    BSGraphics_Renderer_ReadBackStructuredBuffer(BSGraphics_gRenderer, apDismemberComputeData->pOutputStructuredBuffer, (void*)(0x60 + reinterpret_cast<intptr_t>(apDismemberComputeData)), 0x70, 1u);
    apDismemberComputeData->NewVertexBufferSize = apDismemberComputeData->DismembermentComputeOutput.VertexBufferSize;
    BSDismember_DismemberCSData_ClearBuffers((void*)apDismemberComputeData);
    int32_t v = apDismemberComputeData->DismembermentComputeOutput.IndexBufferSize2[3];
    if (v != 255)
        *(uint32_t*)self->intersectedSubSegment = v;
    void* p = apDismemberComputeData->pOriginalTri.m_pObject;
    void* geom;
    geom = ((BSSubIndexTriShape *)p)->GetSegmentData();

    auto t1 = reinterpret_cast<uint64_t>(self->arInput);
    n = BSGeometrySegmentData_GetSubSegmentCount(geom, *(uint32_t*)(t1 + 0x94));
    if (n != 0) {
        uint32_t i = 0;
        uint32_t mask = 1;
        for (; i < n; ++i) {
            if (apDismemberComputeData->DismembermentComputeOutput.IndexBufferSize2[2] & mask)
                BSGeometrySegmentData_DisableSegment(geom, self->arInput->CreationData.uiSeg, i, false);
            mask = (mask << 1) | (mask >> 31);
        }
    } else if (apDismemberComputeData->DismembermentComputeOutput.IndexBufferSize2[2] > 0) {
        BSGeometrySegmentData_DisableSegment(geom, self->arInput->CreationData.uiSeg, 0xff, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_18a1f8d4_operator_call

// @f4 0x1402b6f20  shared/tempeffects/BSDismember.cpp:2713
namespace ns_BSDismember_lambda_ee2718ad_operator_call {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  void set(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  void assign(const Point &p) { set(p.x, p.y, p.z); }
};

struct Row {
  float x, y, z, w;
  void assign(const Row &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    w = r.w;
  }
};
struct __declspec(align(16)) Transform {
  Row m_Rotate[3];
  Point m_Translate;
  float m_fScale;
  Transform() : m_fScale(1.0f) {}
  void assign(const Transform &t) {
    m_Rotate[0].assign(t.m_Rotate[0]);
    m_Rotate[1].assign(t.m_Rotate[1]);
    m_Rotate[2].assign(t.m_Rotate[2]);
    m_Translate.assign(t.m_Translate);
    m_fScale = t.m_fScale;
  }
};

struct ShaderProperty {
  char propertyState[0x30];
  unsigned __int64 flags;
};
struct Geometry;
struct GeometryMethods {
  void *baseMethods[45];
  void (*setState)(Geometry *, unsigned);
  void *geometryMethods[13];
  void *(*getData)(Geometry *);
};
struct Geometry {
  GeometryMethods *methods;
  char sceneState[0x130];
  ShaderProperty *shader;
};
struct AlignedPoint {
  float x, y, z, w;
  operator Point() const { return Point(x, y, z); }
};
struct BSDismember_SeveredLimbData {
  Geometry *spLimb;
  Transform kSharedBoneXForm, kOriginOffset;
  AlignedPoint f3CutPos, f3CutDir;
  bool bMeatCollar;
};
struct SceneState {
  char sceneData[0x8440];
  Point start;
  float unused;
  Point end;
};
struct BGSDismembermentManager_DismemberState {
  char data[0x84];
  float CreationData_fCutRadius, CreationData_fTessellationFactor;
};
struct Context {
  Point *stumpCenter;
  SceneState *__this;
  Point *dimensions;
  BGSDismembermentManager_DismemberState *arInput;
  void **phitbone;
  void **sprootBoneParent;
};
struct BSDismember_Blade {
  Transform kSharedBoneXForm, kOriginOffset;
  Point f3BonePos, f3BonePosAdj, f3Direction, f3RefPoseBinormal, f3RefPoseTangent;
  void *pHitBone;
  float fWidth, fRadius, fBaseTessellation;
  bool bSeveredLimb;
};
struct Visitor {
  BSDismember_Blade *arHitData;
  bool *abMeatCollar;
  BGSDismembermentManager_DismemberState *arShaderData;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(Geometry *, Visitor *);
extern void BSGeometrySegmentData_EnableAllSegments(void *);
extern void BSDismember_AttachSkinPart(Geometry *, void *);
int BSDismember_lambda_ee2718ad_operator_call(Context *context, BSDismember_SeveredLimbData *spdata) {
  Geometry *geometry = spdata->spLimb;
  unsigned __int64 flags = geometry->shader->flags;
  if ((flags & (1ULL << 47)) > 0 || (flags & (1ULL << 40)) > 0) {
    BSDismember_Blade hitdata;
    hitdata.f3BonePos = spdata->f3CutPos;
    hitdata.f3BonePosAdj =
        Point(context->stumpCenter->x, context->stumpCenter->y, context->stumpCenter->z);
    hitdata.f3Direction = Point(spdata->f3CutDir.x, spdata->f3CutDir.y, spdata->f3CutDir.z);
    hitdata.f3RefPoseBinormal =
        Point(context->__this->start.x, context->__this->start.y,
              context->__this->start.z);
    hitdata.f3RefPoseTangent = Point(context->__this->end.x, context->__this->end.y,
                              context->__this->end.z);
    hitdata.fWidth = (context->dimensions->y + context->dimensions->z) * 0.5f;
    hitdata.fRadius = context->arInput->CreationData_fCutRadius;
    hitdata.pHitBone = *context->phitbone;
    hitdata.fBaseTessellation = context->arInput->CreationData_fTessellationFactor;
    hitdata.kSharedBoneXForm.assign(spdata->kSharedBoneXForm);
    hitdata.kOriginOffset.assign(spdata->kOriginOffset);
    hitdata.bSeveredLimb = true;
    bool active = spdata->bMeatCollar;
    if (spdata->spLimb) {
      Visitor visitor = {&hitdata, &active, context->arInput};
      BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(spdata->spLimb, &visitor);
    }
  }
  spdata->spLimb->methods->setState(spdata->spLimb, 0);
  BSGeometrySegmentData_EnableAllSegments(spdata->spLimb->methods->getData(spdata->spLimb));
  BSDismember_AttachSkinPart(spdata->spLimb, *context->sprootBoneParent);
  return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_ee2718ad_operator_call

// @f4 0x1402b7380  shared/tempeffects/BSDismember.cpp:2773
namespace ns_BSDismember_lambda_5a24c1c7_operator_call {
// BSDismember_lambda_5a24c1c7_operator_call: 351 bytes.
// src: PC_PDB_2019 0x1402b7380
// Original source file: Shared/TempEffects/BSDismember.cpp
// A collision-object filter: rejects effects of the wrong kind or with a different
// geometry match, clears the flag on a flagged link, and disables the segments
// that the geometry segment data reports as enabled.

struct Form
{
    virtual void unk00();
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
    virtual void unk58();
    virtual void unk60();
    virtual Form* getLinked();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void setFlag(bool enable);
    virtual void unk170();
    virtual int GetType();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual Form* getTarget();

    uint8_t unk08Pad[0x38];
    Form* match;
    Form* link;
    uint8_t unk50Pad[0xB8];
    uint8_t flag;
};

struct BGSDismembermentManager_DismemberState
{
    uint8_t unk00[0x94];
    int32_t CreationData_uiSeg;
};

struct Context
{
    Form** arDecal;
    BGSDismembermentManager_DismemberState* arInput;
    uint32_t* intersectedSubSegment;
};

struct NiPointer_BSTempEffect
{
    Form* m_pObject;
};

uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* target, int32_t id);
bool BSGeometrySegmentData_GetSegmentEnabled(void* target, int32_t id, uint32_t index);
void BSGeometrySegmentData_DisableSegment(void* target, int32_t id, uint32_t index, uint32_t flags);
void BSGeometrySegmentData_UpdateDrawData(void* target);

int BSDismember_lambda_5a24c1c7_operator_call(Context* context, NiPointer_BSTempEffect* aspTempEffect)
{
    if (aspTempEffect->m_pObject->GetType() != 3)
        return BSContainer::Continue;

    if (aspTempEffect->m_pObject->match != *context->arDecal)
        return BSContainer::Continue;

    Form* node = aspTempEffect->m_pObject->link;
    if (node->flag & 1)
    {
        (*context->arDecal)->setFlag(true);
        return BSContainer::Continue;
    }

    if (Form* child = node->getLinked())
    {
        void* first = child->getTarget();
        void* second = (*context->arDecal)->getTarget();
        uint32_t count = BSGeometrySegmentData_GetSubSegmentCount(first, context->arInput->CreationData_uiSeg);

        if (count != 0)
        {
            for (uint32_t i = 0; i < count; ++i)
            {
                if (*context->intersectedSubSegment == i || !BSGeometrySegmentData_GetSegmentEnabled(first, context->arInput->CreationData_uiSeg, i))
                    BSGeometrySegmentData_DisableSegment(second, context->arInput->CreationData_uiSeg, i, 0);
            }
        }
        else
        {
            if (!BSGeometrySegmentData_GetSegmentEnabled(first, context->arInput->CreationData_uiSeg, 0xff))
                BSGeometrySegmentData_DisableSegment(second, context->arInput->CreationData_uiSeg, 0xff, 0);
        }

        BSGeometrySegmentData_UpdateDrawData(second);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_5a24c1c7_operator_call

// @f4 0x1402b7500  shared/tempeffects/BSDismember.cpp:3016
struct Vector3f // src: reasoned
{
    float x;
    float y;
    float z;
};

struct TransformBlock // src: reasoned
{
    uint32_t flags;
    Vector3f vec;

    void CopyFrom( const TransformBlock& rhs )
    {
        float    z = rhs.vec.z;
        float    y = rhs.vec.y;
        float    x = rhs.vec.x;
        uint32_t f = rhs.flags;
        flags      = f;
        vec.x      = x;
        vec.y      = y;
        vec.z      = z;
    }
};

struct SourceData // src: reasoned
{
    uint64_t       header[6];   // 0x00..0x2F
    TransformBlock block30;     // 0x30..0x3F
    TransformBlock block40;     // 0x40..0x4F
    uint32_t       value50;     // 0x50
    Vector3f       vec54;       // 0x54..0x5F
    float       m_kLocal_m_Translate_x;      // 0x60
    float       m_kLocal_m_Translate_y;      // 0x64
    float       m_kLocal_m_Translate_z;      // 0x68
    float       m_kLocal_m_fScale;      // 0x6C
    uint64_t       extra[18];   // 0x70..0xFF
    void*          m_spCollisionObject; // 0x100
};

struct TargetVftable // src: reasoned
{
    void*       slots[46];
    SourceData* ( *GetData )( void* self, void* outArg );
};

struct TargetObj // src: reasoned
{
    TargetVftable* vftable;
};

struct TargetContainer // src: reasoned
{
    TargetObj* m_pObject;
};

struct TargetHolder // src: reasoned
{
    TargetContainer* aspPrevLimb;
};

uint32_t CopySourceData( TargetHolder* holder, SourceData* dst ) // src: reasoned
{
    if ( dst->m_spCollisionObject == nullptr )
    {
        SourceData* pbone = holder->aspPrevLimb->m_pObject->vftable->GetData(
            holder->aspPrevLimb->m_pObject, &dst->header[2] );
        if ( pbone != nullptr )
        {
            dst->block30.CopyFrom( pbone->block30 );
            dst->block40.CopyFrom( pbone->block40 );
            uint32_t value502 = pbone->value50;
            float    x54 = pbone->vec54.x;
            float    y58 = pbone->vec54.y;
            float    z5c = pbone->vec54.z;
            dst->value50 = value502;
            dst->vec54.x = x54;
            dst->vec54.y = y58;
            dst->vec54.z = z5c;
            dst->m_kLocal_m_Translate_x  = pbone->m_kLocal_m_Translate_x;
            dst->m_kLocal_m_Translate_y  = pbone->m_kLocal_m_Translate_y;
            dst->m_kLocal_m_Translate_z  = pbone->m_kLocal_m_Translate_z;
            dst->m_kLocal_m_fScale  = pbone->m_kLocal_m_fScale;
        }
    }
    return 0;
}

// @f4 0x1402b75d0  shared/tempeffects/BSDismember.cpp:3057
namespace ns_BSDismember_lambda_ff083842_operator_call {
extern "C" void* FixedStrings_strLimbNodeName;
extern "C" void BSGeometrySegmentData_DisableAllSegments(void* self);

extern "C" int BSDismember_lambda_ff083842_operator_call(void* self, NiAVObject* apObject)
{
    if (apObject->m_kName.pData == FixedStrings_strLimbNodeName) {
        return BSVisit::SkipChildren;
    }
    BSGeometry* pgeom = reinterpret_cast<NiAVObject*>(apObject)->IsGeometry();
    if (pgeom != nullptr) {
        BSGeometrySegmentData* psegdata = pgeom->GetSegmentData();
        if (psegdata != nullptr) {
            BSGeometrySegmentData_DisableAllSegments(psegdata);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_ff083842_operator_call

// @f4 0x1402b7620  shared/tempeffects/BSDismember.cpp:3074
namespace ns_BSDismember_lambda_ff083842_helper_func_cdecl {
// BSDismember_lambda_ff083842_helper_func_cdecl: returns 2 when the object's name is the special name; otherwise refreshes the
// geometry of its 3D (slot 8, then slot 59) and returns 0.

struct GeometryData;

void BSGeometrySegmentData_DisableAllSegments(GeometryData* a_geometry);

class BSGeometry
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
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
    virtual GeometryData* GetGeometry();
};

extern void* FixedStrings_strLimbNodeName;

class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* Get3D();

    unsigned int BSDismember_lambda_ff083842_helper_func_cdecl();

    unsigned char pad08[0x8];
    void* m_kName;
};

unsigned int NiAVObject::BSDismember_lambda_ff083842_helper_func_cdecl()
{
    if (m_kName == FixedStrings_strLimbNodeName) {
        return BSVisit::SkipChildren;
    }
    BSGeometry* loaded = Get3D();
    if (loaded) {
        GeometryData* geometry = loaded->GetGeometry();
        if (geometry) {
            BSGeometrySegmentData_DisableAllSegments(geometry);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_ff083842_helper_func_cdecl

// @f4 0x1402b7690  shared/tempeffects/BSDismember.cpp:3086
namespace ns_BSDismember_lambda_39606f33_operator_call {
struct lambda_39606f33 { unsigned int* headGroup; };   // the members used here

layout::hknpBody* bhkNPCollisionObject_AccessBody(uint64_t);

uint32_t BSDismember_lambda_39606f33_operator_call(lambda_39606f33* self, uint64_t apColObj)
{
    if (!(apColObj == 0)) {
        layout::hknpBody* body = bhkNPCollisionObject_AccessBody(apColObj);
        if (!(body == 0)) {
            const uint32_t value2 = body->m_collisionFilterInfo;
            if (!((value2 & 0x1f00) != 0x100)) {
                const uint64_t value3 = reinterpret_cast<uint64_t>(self->headGroup);
                const uint16_t value4 = *reinterpret_cast<const uint16_t*>(reinterpret_cast<uint64_t>(body) + 0x46);
                *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(value4);
                body->m_flags.m_storage = (body->m_flags.m_storage | 0x10000000);
                return BSVisit::Continue;
            }
            body->m_flags.m_storage = (body->m_flags.m_storage | 0x10000000);
            return BSVisit::Continue;
        }
        return BSVisit::Continue;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_39606f33_operator_call

// @f4 0x1402b76f0  shared/tempeffects/BSDismember.cpp:3100
namespace ns_BSDismember_lambda_8108fa60_operator_call {
extern "C" layout::hknpBody* bhkNPCollisionObject_AccessBody(void* self);

struct BSDismember_lambda_8108fa60_operator_call_Struct {
    uint32_t* headGroup;
};

extern "C" int32_t BSDismember_lambda_8108fa60_operator_call(BSDismember_lambda_8108fa60_operator_call_Struct* self, void* apColObj)
{
    if (apColObj != nullptr) {
        layout::hknpBody* body = bhkNPCollisionObject_AccessBody(apColObj);
        if (body != nullptr) {
            uint32_t* ptr = self->headGroup;
            uint16_t value = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(body) + 0x46);
            if (value != *ptr) {
                body->m_flags.m_storage &= 0xEFFFFFFF;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_8108fa60_operator_call

// @f4 0x1402b7750  shared/tempeffects/BSDismember.cpp:3259
namespace ns_BSDismember_lambda_10018551_operator_call {
struct Candidate {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t kind;
};

struct Filter {
    uint32_t* aeLimb;
    uint32_t* ahActor;
};

extern void* BSDismembermentLimbExtraData_sTag;
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
Candidate* NiObjectNET_GetExtraData(void* object, void* type);
void TaskQueueInterface_QueueBiped3DDetach(void* manager, uint32_t* id, void* object, uint32_t flag);

int32_t BSDismember_lambda_10018551_operator_call(Filter* self, void* apGeometry)
{
    if (apGeometry) {
        Candidate* pextra = NiObjectNET_GetExtraData(apGeometry, &BSDismembermentLimbExtraData_sTag);
        if (pextra) {
            uint32_t wanted = *self->aeLimb;
            if (pextra->id == wanted || wanted == (uint32_t)-1) {
                switch (pextra->kind) {
                case 1:
                case 3: {
                    uint32_t id = *self->ahActor;
                    TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &id, apGeometry, 0);
                    break;
                }
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_10018551_operator_call

// @f4 0x1402b7830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismember_lambda_4d194935_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismember_lambda_4d194935_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismember_lambda_4d194935_operator_call

// @f4 0x1402b78b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismember_lambda_10cd3c53_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismember_lambda_10cd3c53_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismember_lambda_10cd3c53_operator_call

// @f4 0x1402b7940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_92956685_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDismember_lambda_92956685_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSDismember_lambda_92956685_operator_call

// @f4 0x1402b7990  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDismember_lambda_92956685_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1402b7a10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_8bb543cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSDismember_lambda_8bb543cd_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDismember_lambda_8bb543cd_operator_call

// @f4 0x1402b7a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_8bb543cd_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSDismember_lambda_8bb543cd_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDismember_lambda_8bb543cd_helper_func_cdecl

// @f4 0x1402b7ae0  game/ai/AIProcess.h:1441
namespace ns_BSDismember_lambda_8aad6262_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_8aad6262_operator_call

// @f4 0x1402b7b20  game/ai/AIProcess.h:1453
namespace ns_BSDismember_lambda_d97c9039_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BSDismember_lambda_d97c9039_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_d97c9039_operator_call

// @f4 0x1402b7b40  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_fef31736_operator_call {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* BSDismember_BSShaderDismembermentExtraData_ctor_bool(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* BSDismember_lambda_fef31736_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismember_BSShaderDismembermentExtraData_ctor_bool(storage, 0);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_fef31736_operator_call

// @f4 0x1402b7ba0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_fef31736_helper_func_cdecl {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* BSDismember_BSShaderDismembermentExtraData_ctor_bool(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* BSDismember_lambda_fef31736_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismember_BSShaderDismembermentExtraData_ctor_bool(storage, 0);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_fef31736_helper_func_cdecl

// @f4 0x1402b7c10  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_d2df51ce_operator_call {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* BSDismember_lambda_d2df51ce_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismembermentExtraData_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_d2df51ce_operator_call

// @f4 0x1402b7c70  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_d2df51ce_helper_func_cdecl {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* BSDismember_lambda_d2df51ce_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismembermentExtraData_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_d2df51ce_helper_func_cdecl

// @f4 0x1402b7d00  game/ai/AIProcess.h:1441
namespace ns_BSDismember_lambda_3859da8f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSDismember_lambda_3859da8f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_3859da8f_operator_call

// @f4 0x1402b7d50  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSSubIndexTriShape {

struct RefPointer {
    RefPointer(BSSubIndexTriShape* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    BSSubIndexTriShape* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSSubIndexTriShape(RefArray* array, BSSubIndexTriShape* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSSubIndexTriShape

// @f4 0x1402b7dc0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_NiAVObject_16 {
extern "C" void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(void* self);

struct BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
    uint8_t unk00[0x30];
    uint32_t Size;
};


extern "C" uint32_t BSTObjectArena_Add_NiAVObject_16(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16* self, RefCounted* aP0)
{
    RefCounted** slot = static_cast<RefCounted**>(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(self));
    if (slot != nullptr) {
        *slot = aP0;
        if (aP0 != nullptr) {
            _InterlockedIncrement(&aP0->refCount);
        }
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject_16

// @f4 0x1402b7e10  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_NiPointer {
extern void BSTBTreePolicy_ClearNode_NiPointer(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_NiPointer(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_NiPointer(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_NiPointer

// @f4 0x1402b7e70  bscore/bstbtree.h:359
extern void BSTBTreePolicy_ClearNode_BSDismember(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSDismember(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSDismember(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}

// @f4 0x1402b7ee0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_NiPointer {

// src: PC_PDB_2019 0x1402b7ee0

struct Node;

struct BSTBTreePolicy {
    uint8_t pad0[0x0C];
    uint32_t uiAllocatedSize;
    uint8_t pad10[0x08];
    Node* pAvailNodes;

    void BSTBTreePolicy_ClearNode_NiPointer(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

struct Node {
    NiRefObject* Entries[6];
    Node* pNodes[7];
    uint32_t uiUsedEntries;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* pool, Node* node);

void BSTBTreePolicy::BSTBTreePolicy_ClearNode_NiPointer(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory) {
    Node* pnode = *appNode;
    if (pnode != nullptr) {
        unsigned int uientry = pnode->uiUsedEntries;
        if (uientry != 0) {
            Node** ppcurr = pnode->pNodes;
            long long offset = (long long)(char*)pnode - (long long)(char*)ppcurr;
            do {
                BSTBTreePolicy_ClearNode_NiPointer(ppcurr, arFunctor, abFreeMemory);
                NiRefObject* object = *(NiRefObject**)((char*)ppcurr + offset);
                if (object != nullptr) {
                    object->DecRefCount();
                }
                ++ppcurr;
            } while (--uientry != 0);
            BSTBTreePolicy_ClearNode_NiPointer(ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, pnode);
            uiAllocatedSize -= 6;
            *appNode = nullptr;
            return;
        }
        pnode->pNodes[0] = pAvailNodes;
        pnode->uiUsedEntries = 0;
        pAvailNodes = pnode;
        *appNode = nullptr;
        return;
    }
    *appNode = nullptr;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_NiPointer

// @f4 0x1402b7fe0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSDismember {
// BSTBTreePolicy_ClearNode_BSDismember: empties a subtree of a block-based map: for a node with keys, every child subtree is emptied first
// (each key's string destroyed after its child), then the last child; the node is then given back
// (BSTObjectArenaScrapAlloc_Deallocate, counting 6 units less) or, when not releasing, put on the spare chain; the link to it is cleared.
// The map and its nodes are private stand-ins in own words (a spare node's first child link holds the next spare);
// BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    const void* data;
};

struct BSTBTreePolicy_Node
{
    BSFixedString Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
    uint8_t unknown06c[0x4];
};

struct BSTBTreePolicy
{
    void BSTBTreePolicy_ClearNode_BSDismember(BSTBTreePolicy_Node*& link, uint32_t* scratch, bool release);
    void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy_Node* node);   // gives a node back

    uint8_t unknown000[0xc];
    int32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

void BSTBTreePolicy::BSTBTreePolicy_ClearNode_BSDismember(BSTBTreePolicy_Node*& appNode, uint32_t* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = appNode;
    if (pnode)
    {
        uint32_t uientry = pnode->uiUsedEntries;
        if (uientry)
        {
            BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
            BSFixedString* key = pnode->Entries;
            do
            {
                BSTBTreePolicy_ClearNode_BSDismember(*ppcurr, arFunctor, abFreeMemory);
                key->~BSFixedString();
                ++ppcurr;
                ++key;
            } while (--uientry);
            BSTBTreePolicy_ClearNode_BSDismember(*ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(pnode);
            uiAllocatedSize -= 6;
        }
        else
        {
            pnode->pNodes[0] = pAvailNodes;
            pnode->uiUsedEntries = 0;
            pAvailNodes = pnode;
        }
    }
    appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSDismember

// @f4 0x1402b80d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const layout::BSPointerHandle_TESObjectREFR* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* previous = 0;
            do {
                if (pentry->Key == arKey->iBits) {
                    removed = true;
                    **arFunctor = pentry->Value;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->pTerminator) {
                        if (previous)
                            previous->pNext = table->pTerminator;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->uiFree;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->pTerminator);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData

// @f4 0x1402b8200  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SeveredLimbData {
class NiAVObject {
public:
    virtual ~NiAVObject();
    volatile long refCount;
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

namespace BSDismember {
struct SeveredLimbData {
    NiPointer<NiAVObject> limb;
    NiTransform localTransform, worldTransform;
    NiPoint4 linearVelocity, angularVelocity;
    unsigned char flags;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator : public BSTArrayHeapAllocator {};
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};
typedef BSDismember::SeveredLimbData Limb;
template <> template <>
// src: PC_PDB_2019 0x1402b8200
void BSTArray<Limb, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const Limb&>(
    unsigned aiStartIndex, unsigned aiCount, const Limb& aP0)
{
    Limb *next = static_cast<Limb*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Limb(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_SeveredLimbData

// @f4 0x1402b82e0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSSubIndexTriShape {
struct BSSubIndexTriShape { void* v; long m_uiRefCount; };
struct BSTArray_NiPointer_BSSubIndexTriShape { BSSubIndexTriShape** pBuffer; };
void BSTArray_ConstructItems_BSSubIndexTriShape(BSTArray_NiPointer_BSSubIndexTriShape* self, uint32_t aiStartIndex, uint32_t aiCount, BSSubIndexTriShape* aP0)
{
    BSSubIndexTriShape** slot = self->pBuffer + aiStartIndex;
    if (!aiCount) return;
    uint64_t cnt = aiCount;
    for (; cnt; --cnt) {
        if (slot) {
            *slot = aP0;
            if (aP0) _InterlockedIncrement(&aP0->m_uiRefCount);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSSubIndexTriShape

// @f4 0x1402b8310  bscore/BSTObjectArena.h:299
namespace ns_BSTObjectArena_CopyTo_HavokBodySaveLoad {
// src: PC_PDB_2019 0x1402b8310


template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    struct const_iterator {
        char* pPos;
        Page* pPage;

        const_iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }

        const_iterator& operator++() {
            char* endBuf = pPage->cBuffer + BufferSizeC;
            pPos += sizeof(T);
            if (pPos >= endBuf) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        bool operator!=(const const_iterator& o) const { return pPos != o.pPos; }
    };

    const_iterator begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? end()
            : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    const_iterator end() const {
        char* pos = pCurrAddPos;
        if (pCurr) {
            char* endBuf = pCurr->cBuffer + BufferSizeC;
            if (pos >= endBuf && pCurr->pNext) {
                pos = pCurr->pNext->cBuffer;
            }
        }
        return const_iterator(pos, 0);
    }

    __forceinline void FreeHeadPage() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = next;
    }

    __forceinline void PopFront() {
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage();
        }
        --Size;
    }

    __forceinline void Clear() {
        while (Size != 0) {
            PopFront();
        }
        while (pHead != 0) {
            FreeHeadPage();
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    uint32_t Add(const T& arItem);

    template <class DestAllocT, uint32_t DestPageCount>
    void CopyTo(BSTObjectArena<T, DestAllocT, DestPageCount>& arDestObjectArena) const;
};

template <>
template <>
void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<
    BSTObjectArenaHeapAlloc,
    16>(
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& arDestObjectArena) const {
    arDestObjectArena.Clear();
    for (const HavokBodySaveLoad& item : *this) {
        arDestObjectArena.Add(item);
    }
}
}   // namespace ns_BSTObjectArena_CopyTo_HavokBodySaveLoad

// @f4 0x1402b8490  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_086fc42d {
struct Bound
{
    uint32_t limit;
};

struct BSTObjectArena_Page
{
    uint32_t cBuffer[0x20];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32
{
    uint8_t unknown000[8];
    BSTObjectArena_Page* pHead;
    uint8_t unknown010[0x20];
    uint32_t* pCurrHeadPos;
    uint32_t Size;
};

uint32_t BSTObjectArena_ForEach_lambda_086fc42d(BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32* object, Bound* aFunctor[2])
{
    BSTObjectArena_Page* block = object->pHead;
    uint32_t remaining = object->Size;
    uint32_t* current = object->pCurrHeadPos;
    uint32_t* end = block->cBuffer + 0x20;

    while (remaining != 0)
    {
        Bound* lower = aFunctor[0];
        uint32_t value = *current;
        --remaining;
        if (lower->limit == (uint32_t)-1 || value < lower->limit)
            lower->limit = value;

        Bound* upper = aFunctor[1];
        if (upper->limit == (uint32_t)-1 || value > upper->limit)
            upper->limit = value;

        ++current;
        if (current >= end)
        {
            block = block->pNext;
            if (block != NULL)
            {
                current = block->cBuffer;
                end = block->cBuffer + 0x20;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_086fc42d

// @f4 0x1402b8510  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_18a1f8d4 {
struct Item;
struct Context;

uint32_t BSDismember_lambda_18a1f8d4_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_18a1f8d4(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSDismember_lambda_18a1f8d4_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_18a1f8d4

// @f4 0x1402b8580  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_1d4dc538 {
// Element type of the pointer array and the context handed to the per-element
// worker; both are opaque here.
struct Element;
struct Context;

// Per-element worker: processes one element, returns 1 to continue the scan.
int BSDismember_lambda_1d4dc538_operator_call(Context* context, Element* element);

// Pointer array: block at +0x00, element count at +0x10.
struct BSTArray_BSDismember_DismemberCSData_ptr {
    Element** pBuffer;   // +0x00
    void* allocator;  // +0x08
    uint32_t iSize;    // +0x10

    bool empty() const { return iSize == 0; }
    Element** begin() const { return empty() ? 0 : pBuffer; }
    Element** end() const { return empty() ? 0 : pBuffer + iSize; }
};

// Calls BSDismember_lambda_1d4dc538_operator_call on every element until one returns something other
// than 1, and returns that value; an empty array or an all-1 array yields 1.
int BSTArray_ForEach_lambda_1d4dc538(BSTArray_BSDismember_DismemberCSData_ptr* self, Context* functor)
{
    Element** it = self->begin();
    Element** end = self->end();
    int result = 1;
    while (it != end && (result = BSDismember_lambda_1d4dc538_operator_call(functor, *it)) == 1) {
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_1d4dc538

// @f4 0x1402b86c0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_566f5ad3 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_566f5ad3_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_566f5ad3(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_566f5ad3_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_566f5ad3

// @f4 0x1402b8730  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_5a24c1c7 {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult BSDismember_lambda_5a24c1c7_operator_call(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult BSTArray_ForEach_lambda_5a24c1c7(const SceneEntries* collection, SceneVisitor* functor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = BSDismember_lambda_5a24c1c7_operator_call(functor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5a24c1c7

// @f4 0x1402b87a0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_ba99fd58 {
class NiAVObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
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
    virtual void SetAppCulled(uint32_t value);
};

struct Node
{
    NiAVObject* elements[0x10];
    Node* next;
};

struct Container
{
    Node* node;
    uint8_t DeleteThis[0x20];
    NiAVObject** element;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_ba99fd58(Container* container)
{
    Node* pcurr = container->node;
    uint32_t uinumObj = container->count;
    NiAVObject** element = container->element;
    NiAVObject** end = pcurr->elements + 0x10;

    while (uinumObj != 0)
    {
        NiAVObject* current = *element;
        --uinumObj;
        current->SetAppCulled(0);
        ++element;
        if (element >= end)
        {
            pcurr = pcurr->next;
            if (pcurr != 0)
            {
                element = pcurr->elements;
                end = pcurr->elements + 0x10;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_ba99fd58

// @f4 0x1402b8820  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_e8687ea8 {

struct Secondary
{
    uint8_t  unk00[0x128];
    void**   targets;   // +0x128
    uint16_t unk130;    // +0x130
    uint16_t count;     // +0x132
};

struct Visual;

struct NiObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Secondary* IsNode();  // +0x20
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Visual* IsGeometry();        // +0x40
};

struct Entry
{
    NiObject* object;  // +0x00
    bool           flag;    // +0x08
    uint8_t        pad[7];
};

struct BSTObjectArena_Page
{
    Entry cBuffer[16];
    BSTObjectArena_Page* pNext;   // +0x100
};

struct BSTObjectArena
{
    BSTObjectArena_Page*  pHead;       // +0x00
    uint8_t          DeleteThis[0x20];
    Entry* pCurrHeadPos;    // +0x28
    uint32_t         Size;  // +0x30
};

struct BSPointerHandle_TESObjectREFR
{
    uint32_t iBits;
};

struct TaskQueue;

extern BSFixedString BSDismembermentExtraData_sTag;
extern TaskQueue* TaskQueueInterface_pInstance;

extern "C" void* NiObjectNET_GetExtraData(Visual* object, const BSFixedString& name);
extern "C" void  BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(void* data, uint32_t limb);
extern "C" uint32_t BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(void* target, bool* detachFlag);
extern "C" void  TaskQueueInterface_QueueBiped3DDetach(TaskQueue* queue, BSPointerHandle_TESObjectREFR* handle,
                               NiObject* object, bool flag);

// src: PC_PDB_2019 0x1402b8820
int BSTObjectArena_ForEach_lambda_e8687ea8(BSTObjectArena* list, uint32_t** aFunctor)
{
    BSTObjectArena_Page* pcurr = list->pHead;
    uint32_t uinumObj = list->Size;
    Entry* pobj = list->pCurrHeadPos;
    Entry* pend = pcurr->cBuffer + 16;

    while (uinumObj != 0)
    {
        NiObject* object = pobj->object;
        bool detach = false;
        memset(&detach, 0, 1);
        --uinumObj;
        uint32_t limb = 0;

        if (object != 0)
        {
            Visual* visual = object->IsGeometry();
            if (visual != 0)
            {
                void* data = NiObjectNET_GetExtraData(visual, BSDismembermentExtraData_sTag);
                if (data != 0)
                {
                    do
                    {
                        BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(data, limb);
                        ++limb;
                    } while (limb < 16);
                }
            }
            else
            {
                Secondary* secondary = object->IsNode();
                if (secondary != 0)
                {
                    uint32_t count = secondary->count;
                    uint32_t index = 0;
                    if (count != 0)
                    {
                        uintptr_t offset = 0;
                        do
                        {
                            if (limb == 1)
                                break;
                            void** base = secondary->targets;
                            void* target = *(void**)((char*)base + offset);
                            limb = BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(target, &detach);
                            ++index;
                            offset += sizeof(void*);
                        } while (index < count);
                    }
                }
            }
        }

        {
            BSPointerHandle_TESObjectREFR handle;
            handle.iBits = aFunctor[0][0];
            TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &handle, pobj->object, pobj->flag);
        }
        ++pobj;
        if (pobj >= pend)
        {
            pcurr = pcurr->pNext;
            if (pcurr != 0)
            {
                pobj = pcurr->cBuffer;
                pend = pcurr->cBuffer + 16;
            }
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_e8687ea8

// @f4 0x1402b89a0  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_95892aa1_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_95892aa1_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1

// @f4 0x1402b8a10  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a925fb6c {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult BSDismember_lambda_a925fb6c_operator_call(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult BSTArray_ForEach_lambda_a925fb6c(const SceneEntries* collection, SceneVisitor* functor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = BSDismember_lambda_a925fb6c_operator_call(functor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a925fb6c

// @f4 0x1402b8a80  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_b5afb8ab_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_b5afb8ab_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab

// @f4 0x1402b8af0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b9bbc979 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_b9bbc979_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_b9bbc979(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_b9bbc979_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b9bbc979

// @f4 0x1402b8b60  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c90618e4 {
// BSTArray<BSDismember::DismemberCSData*,BSTArrayHeapAllocator>::ForEach<<lambda_c90618e4b80914671ef5f5fa35f54d2d> >
// src: PC_PDB_2019 0x1402b8b60
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

namespace BSGraphics {
class StructuredBuffer;
class Renderer
{
public:
    bool IsBufferWritePending(StructuredBuffer& arBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer; // BSGraphics::Renderer instance

namespace BSDismember {
struct DismemberCSData
{
    char pad[0x100];
    BSGraphics::StructuredBuffer* pBuffer; // +0x100
};
}

// lambda: [&iPending](BSDismember::DismemberCSData* apData)
struct Lambda
{
    int& riPending;
    BSContainer::ForEachResult operator()(BSDismember::DismemberCSData* apData) const
    {
        riPending = BSGraphics_gRenderer.IsBufferWritePending(*apData->pBuffer);
        return (BSContainer::ForEachResult)(riPending == 0);
    }
};

struct DataArray
{
    BSDismember::DismemberCSData** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    BSDismember::DismemberCSData* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BSDismember::DismemberCSData* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_ForEach_lambda_c90618e4(const Lambda& functor) const;
};

BSContainer::ForEachResult DataArray::BSTArray_ForEach_lambda_c90618e4(const Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSDismember::DismemberCSData* const* it = begin(), *const* last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c90618e4

// @f4 0x1402b8c70  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_da660c44_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_da660c44_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44

// @f4 0x1402b8ce0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e4217d57 {
struct Item;
struct Context;

uint32_t BSDismember_lambda_e4217d57_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_e4217d57(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSDismember_lambda_e4217d57_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4217d57

// @f4 0x1402b8d50  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_SeveredLimbData {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    Stop = 0,
    Continue = 1,
};
}  // namespace BSContainer


// One severed limb the manager spawned for a cut.  src: PDB 1.10.155
struct SeveredLimbData {
    void* spLimb;  // NiPointer<BSSubIndexTriShape>
    void* padOwner;
    __declspec(align(16)) NiTransform kSharedBoneXForm;
    NiTransform kOriginOffset;
    NiPoint3 f3CutPos;
    NiPoint3 f3CutDir;
    bool bMeatCollar;
    char padEnd[23];
};

// BSTArray<SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>  src: PDB 1.10.155
class SeveredLimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SeveredLimbData* begin() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data);
        }
        return p;
    }

    SeveredLimbData* end() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data) + size;
        }
        return p;
    }
};

// The cut lambda the caller visits the limbs with.  src: PDB 1.10.155
struct CutVisitor {
};

BSContainer::ForEachResult BSDismember_lambda_ee2718ad_operator_call(CutVisitor* visitor, SeveredLimbData* limb);

// BSTArray<SeveredLimbData, ...>::ForEach<cut lambda>  src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_SeveredLimbData(SeveredLimbArray* limbs, CutVisitor* functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (SeveredLimbData*it = limbs->begin(), *itEnd = limbs->end(); it != itEnd; ++it) {
        result = BSDismember_lambda_ee2718ad_operator_call(functor, it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SeveredLimbData

// @f4 0x1402b8e00  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_1047db3c {
class BSDismemberSkinInstance;

extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;   // the RTTI the visit skips (no map name)

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1();
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
};


// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

class Actor
{
public:
    bool IsSkinnedToLimb(NiAVObject* apObject, unsigned char aucLimb);
};

class BSDismember
{
public:
    char cPad00[0x50];
    NiAVObject* pSkipObject;   // 0x50
};

struct DismemberLimbData
{
    char cPad000[0x120];
    unsigned char ucLimb;   // 0x120
};

// The closure of the geometry visit's lambda (<lambda_e74b430e2a980466f22f9ed28213d61e>; it captures nothing).
struct lambda_e74b430e2a980466f22f9ed28213d61e
{
};
void BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(NiAVObject* apObject, const lambda_e74b430e2a980466f22f9ed28213d61e& aFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda_e74b...> (no map name)

// The closure of the BSDismember.cpp lambda this visit runs (captures this, the actor and the limb data by reference).
struct lambda_1047db3c21be5c664b63f20e9170f61d
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild != pThis->pSkipObject && apChild->GetRTTI() != &BSFlattenedBoneTree_ms_RTTI)
        {
            const unsigned char ucLimb = rpLimbData->ucLimb;
            if (rpActor->IsSkinnedToLimb(apChild, ucLimb))
                BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(apChild, lambda_e74b430e2a980466f22f9ed28213d61e());
        }
        return BSContainer::Continue;
    }

    BSDismember* pThis;
    Actor*& rpActor;
    DismemberLimbData*& rpLimbData;
};

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    char cPad008[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int uicurChild = 0; eResult == BSContainer::Continue && uicurChild < m_kChildren.GetSize(); ++uicurChild)
    {
        NiAVObject* pchild = m_kChildren.GetAt(uicurChild);
        if (pchild)
            eResult = aFunctor(pchild);
    }
    return eResult;
}

// src: PC_PDB_2019 0x1402b8e00
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_1047db3c21be5c664b63f20e9170f61d>(
    const lambda_1047db3c21be5c664b63f20e9170f61d& aFunctor) const;
}   // namespace ns_NiNode_ForEachChild_lambda_1047db3c

// @f4 0x1402b8eb0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_ccbfbb41 {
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
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// The collision object of a scene-graph object.  src: RTTI

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound m_kWorldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> m_spCollisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_ba8e1b116edc8d46e41cf1772067fdd2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_ccbfbb41(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace bhkUtilFunctions {
// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld  // src: modding community (Buffout 4 PDB)
void RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// _lambda_ba8e1b116edc8d46e41cf1772067fdd2_: takes the physics of each child out of the world (its type has no name in
// C++).
struct RemovePhysicsBa8e1b11 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        if (child->m_spCollisionObject.get()) {
            bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
            removed = true;
        }
        return BSContainer::Continue;
    }

    bool& removed;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_ccbfbb41<RemovePhysicsBa8e1b11>(RemovePhysicsBa8e1b11& aFunctor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (uint32_t uicurChild = 0; result == BSContainer::Continue && uicurChild < m_kChildren.m_usSize; ++uicurChild) {
        NiAVObject* pchild = m_kChildren.m_pBase[uicurChild].get();
        if (pchild) {
            result = aFunctor(pchild);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ccbfbb41

// @f4 0x1402b8f20  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_ba8e1b11 {
class NiNode;

namespace BSDismember
{
    class FindRootFunctor
    {
    public:
        bool DoFind(NiNode* node);
    };
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

struct NiTObjectArray_NiPointer_NiAVObject
{
    const void* const* vtable;  // 00
    NiAVObject** m_pBase;          // 08
    uint16_t m_usMaxSize;           // 10
    uint16_t m_usSize;              // 12
    uint16_t m_usESize;         // 14
    uint16_t m_usGrowBy;            // 16
};

struct CountRootsFunctor
{
    BSDismember::FindRootFunctor* finder;  // 00
    int* count;                            // 08

    void operator()(NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && finder->DoFind(node))
            ++*count;
    }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiTObjectArray_NiPointer_NiAVObject m_kChildren;  // 120

    int ForEachChild(CountRootsFunctor& functor);
};

// Visits every child node with the functor.
int NiNode::ForEachChild(CountRootsFunctor& aFunctor)
{
    uint32_t uicurChild = 0;
    bool done = false;
    while (!done)
    {
        if (uicurChild >= m_kChildren.m_usSize)
            done = true;
        else
        {
            NiAVObject* pchild = m_kChildren.m_pBase[uicurChild];
            if (pchild)
                aFunctor(pchild);
            ++uicurChild;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ba8e1b11

// @f4 0x1402b8fa0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_cca81bb2 {
class NiNode;

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// The vtables of the scrap allocator's array functor and of its base.
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'
extern const char BSTArrayBase_IAllocatorFunctor_vftable;   // BSTArrayBase::IAllocatorFunctor::`vftable'

// The scrap allocator's array functor as its two words. The shared header's functor has no destructor, so the
// base vtable reset the functor's destruction leaves behind is written out here.
struct ScrapAllocatorFunctor {
    const void* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        ScrapAllocatorFunctor functor;
        functor.pVtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiCapacity, sizeof(T));
        functor.pVtable = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(pData) + uiIndex;
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual NiNode* IsNode() const;
};


template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    const T& GetAt(uint32_t i) const { return m_pBase[i]; }
};

class NiNode;

namespace BSDismember {
    class CloneBoneFunctor {
        NiNode* DoClone(NiNode* apNode, bool abFlagA, bool abFlagB);
        friend struct CloneChildren;
    };

    // The lambda of CloneBoneFunctor that clones each child node into the result array.
    struct CloneChildren {
        CloneBoneFunctor* pThis;
        bool* pFlagA;
        bool* pFlagB;
        bool* pFlagC;
        BSScrapArray<NiNode*>* pClones;

        BSContainer::ForEachResult operator()(NiNode* apChild) const {
            NiNode* pClone = pThis->DoClone(apChild, *pFlagB | *pFlagA, *pFlagC);
            if (pClone) {
                pClones->Add(pClone);
            }
            return BSContainer::Continue;
        }
    };
}

class NiNode : public NiAVObject {
public:
    // ForEachChild<lambda>, instantiated for the clone lambda (the lambda's name cannot be written).
    BSContainer::ForEachResult ForEachChild(const BSDismember::CloneChildren& aFunctor) const;

    void* pUnknown08;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    NiCollisionObject* m_spCollisionObject;
    void* m_uFlags;
    void* uiUserData;
    void* pUnknown118;
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1402b8fa0
// NiNode::ForEachChild<<lambda_cca81bb2faf6195e0aeb7312a7cff533> >
BSContainer::ForEachResult NiNode::ForEachChild(const BSDismember::CloneChildren& aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    uint32_t uicurChild = 0;
    do {
        if (uicurChild >= m_kChildren.GetSize()) break;
        NiAVObject* pchild = m_kChildren.GetAt(uicurChild);
        if (pchild) {
            NiNode* pNode = pchild->IsNode();
            if (pNode) {
                eResult = aFunctor(pNode);
            }
        }
        ++uicurChild;
    } while (eResult == BSContainer::Continue);
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_cca81bb2

// @f4 0x1402b90b0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_ec2ceb63 {
class NiNode;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiExtraData : public NiRefObject
{
public:
    char m_kName[0x8];
    unsigned int uiUnk18;  // 0x18
};

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;   // slot 2
    virtual NiNode* IsNode();        // slot 4 (overloads are laid out in reverse)
    virtual const NiNode* IsNode() const;  // slot 3
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
};

extern const BSFixedString BSDismembermentLimbExtraData_sTag;

struct BGSDismembermentManager_DismemberState
{
    char cUnk00[0x8c];
    unsigned int CreationData_eLimb;  // 0x8C
};

// The BSDismember.cpp lambda: finds the child node tagged with the request's id.
struct lambda_ec2ceb6391c7248898396184d2381c55
{
    NiPointer<NiNode>& sppreviousLimbReplacement;           // 0x00 (captured by reference)
    const BGSDismembermentManager_DismemberState* arInput;  // 0x08
};

class NiNode : public NiAVObject
{
public:
    char cUnk10[0x120 - 0x10];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 0x120

    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;
};

// src: PC_PDB_2019 0x1402b90b0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<lambda_ec2ceb6391c7248898396184d2381c55>(const lambda_ec2ceb6391c7248898396184d2381c55& aFunctor) const
{
    BSContainer::ForEachResult econtinue = BSContainer::Continue;
    for (unsigned int uicurChild = 0; econtinue == BSContainer::Continue && uicurChild < m_kChildren.m_usSize; ++uicurChild)
    {
        NiAVObject* pchild = m_kChildren.m_pBase[uicurChild].m_pObject;
        if (pchild)
        {
            NiExtraData* pExtra = pchild->GetExtraData(BSDismembermentLimbExtraData_sTag);
            if (pExtra && pExtra->uiUnk18 == aFunctor.arInput->CreationData_eLimb)
            {
                aFunctor.sppreviousLimbReplacement = pchild->IsNode();
                econtinue = BSContainer::Stop;
            }
            else
                econtinue = BSContainer::Continue;
        }
    }
    return econtinue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ec2ceb63

// @f4 0x1402b9180  game/ai/ProcessLists.h:504
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_ForEach_lambda_5a24c1c7(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct LockedUpdater {
    uint8_t pad00[0xf8];
    uint8_t GlobalTempEffectA[0x18];
    BSSpinLock GlobalEffectsLock;

    void UpdateMember(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_ForEach_lambda_5a24c1c7.
// src: reasoned name
void LockedUpdater::UpdateMember(void* arg) {
    AutoLock guard(&GlobalEffectsLock);
    BSTArray_ForEach_lambda_5a24c1c7(GlobalTempEffectA, arg);
}

// @f4 0x1402b9200  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSDismember {
struct BSTScatterTableEntry
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSDismember(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const layout::BSPointerHandle_TESObjectREFR* aKey, void** aValue)
{
	BSTScatterTableEntry* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == aKey->iBits)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSDismember

// @f4 0x1402b9270  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_FinalizeDismembermentData_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    BSTScatterTableEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_FinalizeDismembermentData_NoOpPreviousValueFunctor(HashTable* table, BSTScatterTableEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    BSTScatterTableEntry* found = 0;
    BSTScatterTableEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->pNext != 0) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_FinalizeDismembermentData_NoOpPreviousValueFunctor

// @f4 0x1402b9390  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d9a62709 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Object;

struct NiExtraDataContainer
{
    Object** ExtraA_pBuffer;       // 0x00
    char pad08[0x18 - 0x8];
    BSReadWriteLock Lock;           // 0x18

    Object* NiExtraDataContainer_GetOrCreate_lambda_d9a62709(const void* key, void* source);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* self, const void* key) throw();
Object* BSDismember_lambda_d9a62709_operator_call(void* source) throw();
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* self, Object* object) throw();
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* self) throw();

Object* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate_lambda_d9a62709(const void* arKey, void* arFunc)
{
    BSAutoWriteLock guard(&Lock);
    Object* result;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0)
    {
        result = ExtraA_pBuffer[(uint32_t)index];
    }
    else
    {
        result = BSDismember_lambda_d9a62709_operator_call(arFunc);
        if (result)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d9a62709

// @f4 0x1402b94e0  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_d2df51ce(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct NiObjectNET {
    uint64_t unk00[4];
    SubMap* pExtra;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void NiObjectNET::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!pExtra) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&pExtra), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d2df51ce(pExtra, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce

// @f4 0x1402b9620  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d9a62709 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_d9a62709(SubMap* sub, void* a2, void* a3);

extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct NiObjectNET {
    uint64_t unk00[4];
    SubMap* pExtra;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void NiObjectNET::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!pExtra) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&pExtra, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d9a62709(pExtra, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d9a62709

// @f4 0x1402b9760  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_fef31736 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_fef31736(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct NiObjectNET {
    uint64_t unk00[4];
    SubMap* pExtra;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void NiObjectNET::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!pExtra) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&pExtra, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_fef31736(pExtra, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_fef31736

// @f4 0x1402b98a0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData {
extern uint8_t BSDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(uint64_t self)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(self, (uint64_t)BSDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData

// @f4 0x1402b98c0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_NiObjectNET_GetOrCreateExtraDataType {
extern uint8_t BSDismember_BSShaderDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_lambda_fef31736(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType(uint64_t self)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_lambda_fef31736(self, (uint64_t)BSDismember_BSShaderDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraDataType

// @f4 0x1402ba1e0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_NiPointer {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    char field_00[0xc];
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(BSTBTreePolicy* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_NiPointer(BSTBTreePolicy* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->pRoot) {
        Node* node = pool->pAvailNodes;
        if (node) {
            pool->pAvailNodes = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(pool, &pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_NiPointer

// @f4 0x1402ba280  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    char field_00[0xc];
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(BSTBTreePolicy* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSDismember(BSTBTreePolicy* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->pRoot) {
        Node* node = pool->pAvailNodes;
        if (node) {
            pool->pAvailNodes = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(pool, &pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember

// @f4 0x1402ba320  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_FinalizeDismembermentData {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t field_04;
    uint64_t Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_FinalizeDismembermentData(BSTScatterTableBase* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->pTable;
    if (pentry) {
        for (uint32_t uisize = table->uiSize; uisize-- != 0;) {
            if (pentry->pNext) {
                uint32_t key = pentry->Key;
                aFunctor(&key, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            BSTScatterTableEntry* storage = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_FinalizeDismembermentData

// @f4 0x1402ba3e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_2c9595df {
struct PoolEntryObject;
struct VisitOwner;

void FinalizeDismembermentForActor(uint32_t* key, VisitOwner* owner);
void FinalizeDismembermentData_dtor(PoolEntryObject* object);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t unk04;
    PoolEntryObject* Value;
    int64_t pNext;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry* pTable;
};

int BSTScatterTableBase_KillTable_lambda_2c9595df(BSTScatterTableBase* self, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = self->pTable;
    if (pentry != nullptr)
    {
        for (uint32_t uisize = self->uiSize; uisize-- != 0;)
        {
            if (pentry->pNext != 0)
            {
                PoolEntryObject* object = pentry->Value;
                uint32_t key = pentry->Key;
                FinalizeDismembermentForActor(&key, (VisitOwner*)object);
                if (object != nullptr)
                {
                    FinalizeDismembermentData_dtor(object);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
                }
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            BSTScatterTableEntry* released = self->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->uiSize = 0;
            self->pTable = nullptr;
        }
    }
    else
    {
        self->uiSize = 0;
    }
    self->uiFree = self->uiSize;
    self->uiLastFree = self->uiSize;
    return self->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_2c9595df

// @f4 0x1402ba4f0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSDismember {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t BSFixedString_QString(const uint64_t& key);

bool BSTBTreePolicy_Search_BSDismember(Node* apNode, const uint64_t& arKey)
{
    do
    {
        uint32_t uiused = apNode->keyCount;
        uint32_t uileft = 0;
        uint32_t uiright = uiused;
        while (uileft < uiright)
        {
            uint32_t uiindex = (uileft + uiright) >> 1;
            uint64_t keyHash = BSFixedString_QString(arKey);
            if (keyHash <= BSFixedString_QString(apNode->keys[uiindex]))
                uiright = uiindex;
            else
                uileft = uiindex + 1;
        }
        if (uiright < uiused && apNode->keys[uiright] == arKey)
            return true;
        apNode = apNode->children[uiright];
    } while (apNode);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSDismember

// @f4 0x1402ba5b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSDismember {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint32_t& newKey, const uint64_t& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDismember

// @f4 0x1402ba720  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_uint_BSDismember_BoneMapEntry_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_BSDismember(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_uint_BSDismember_BoneMapEntry_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSDismember(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_uint_BSDismember_BoneMapEntry_NoOpFunctor

// @f4 0x1402ba740  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_NiPointer(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_NiPointer(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_NoOpFunctor

// @f4 0x1402ba760  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSDismember(BSTScatterTableBase* object, void* first, uint32_t key, layout::BSPointerHandle_TESObjectREFR* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_FinalizeDismembermentData(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSDismember(BSTScatterTableBase* object, layout::BSPointerHandle_TESObjectREFR* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, aKey->iBits, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSDismember(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_FinalizeDismembermentData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember

// @f4 0x1402ba7f0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb {
struct TraversalVisitor;

int BSDismember_lambda_ab6f60cb_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        result = BSDismember_lambda_ab6f60cb_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* pnode = apAVObject->GetChildren();
            if (pnode) {
                unsigned int icount = pnode->childCount;
                for (; i < icount && result != 1; ++i) {
                    TraversalNode* child = static_cast<TraversalNode*>(pnode->children[i]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb

// @f4 0x1402ba8c0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff083842 {
struct NiNode;
struct BSGeometry;
struct BSGeometrySegmentData;

// NiAVObject  // src: PDB 1.10.155
struct NiAVObject
{
    virtual void dtr() {}
    virtual void DeleteThis() {}
    virtual void* GetRTTI() { return nullptr; }
    virtual const NiNode* IsNode() { return nullptr; }
    virtual NiNode* IsNode_2() { return nullptr; }          // vtable +0x20
    virtual void* IsSwitchNode() { return nullptr; }
    virtual void* IsFadeNode() { return nullptr; }
    virtual void* IsMultiBoundNode() { return nullptr; }
    virtual BSGeometry* IsGeometry() { return nullptr; }    // vtable +0x40

    char pad0[0x8];
    BSFixedString m_kName;   // 0x10
};

// NiPointer<NiAVObject>  // src: PDB 1.10.155
struct NiPointer_NiAVObject
{
    NiAVObject* m_pObject;
};

// NiTObjectArray<NiPointer<NiAVObject> >  // src: PDB 1.10.155
struct NiTObjectArray_NiPointer_NiAVObject
{
    void* vftable;                    // 0x00
    NiPointer_NiAVObject* m_pBase;          // 0x08
    unsigned short m_usMaxSize;       // 0x10
    unsigned short m_usSize;          // 0x12
};

// NiNode  // src: PDB 1.10.155
struct NiNode
{
    void* vftable;
    char pad0[0x118];
    NiTObjectArray_NiPointer_NiAVObject m_kChildren;   // 0x120
};

// BSGeometry  // src: PDB 1.10.155
struct BSGeometry
{
    virtual void v0() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void UpdateControllers() {}
    virtual void PerformOp() {}
    virtual void AttachProperty() {}
    virtual void SetMaterialNeedsUpdate() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() {}
    virtual void SetAppCulled() {}
    virtual void GetObjectByName() {}
    virtual void SetSelectiveUpdateFlags() {}
    virtual void UpdateDownwardPass() {}
    virtual void UpdateSelectedDownwardPass() {}
    virtual void UpdateRigidDownwardPass() {}
    virtual void UpdateWorldBound() {}
    virtual void UpdateWorldData() {}
    virtual void UpdateTransformAndBounds() {}
    virtual void UpdateTransforms() {}
    virtual void PreAttachUpdate() {}
    virtual void PostAttachUpdate() {}
    virtual void OnVisible() {}
    virtual void UpdatePropertyControllers() {}
    virtual BSGeometrySegmentData* GetSegmentData() { return nullptr; }   // vtable +0x1d8
};

// BSGeometrySegmentData::DisableAllSegments  // src: PDB 1.10.155
void BSGeometrySegmentData_DisableAllSegments(BSGeometrySegmentData* apSegmentData);

// FixedStrings::strLimbNodeName  // src: PDB 1.10.155
extern BSFixedString FixedStrings_strLimbNodeName;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVC_Continue = 0,   // src: reasoned
        BSVC_Abort = 1,      // src: reasoned
    };
}

// Visitor functor of the dismembered-limb pass  // src: PDB 1.10.155
struct LimbDismemberVisitor;

// BSVisit::TraverseScenegraphAVObjects<<lambda_ff08384228dd0cc010a0f640ff5d3bc0> >  // src: PC_PDB_2019 0x1402ba8c0
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_ff083842(NiAVObject* apAVObject, const LimbDismemberVisitor& visitor)
{
    BSVisit::BSVisitControl econtrol = BSVisit::BSVC_Continue;
    if (apAVObject != nullptr && apAVObject->m_kName.pData != FixedStrings_strLimbNodeName.pData) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry != nullptr) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData != nullptr)
                BSGeometrySegmentData_DisableAllSegments(pSegmentData);
        }

        NiNode* pnode = apAVObject->IsNode_2();
        if (pnode != nullptr) {
            unsigned int icount = pnode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < icount; ++i) {
                if (econtrol == ::BSVisit::Stop)
                    break;
                NiPointer_NiAVObject* pChildren = pnode->m_kChildren.m_pBase;
                NiAVObject* pChild = pChildren[i].m_pObject;
                econtrol = BSVisit_TraverseScenegraphAVObjects_lambda_ff083842(pChild, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff083842

// @f4 0x1402ba9b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_10018551 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSDismember_lambda_10018551_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_10018551(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSDismember_lambda_10018551_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_10018551(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_10018551

// @f4 0x1402baa70  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSDismember_lambda_4d6011ae_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSDismember_lambda_4d6011ae_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae

// @f4 0x1402bab30  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aac01282 {
struct Node;
struct BSGeometry;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

struct BSGeometry {
    uint8_t field00[0x108];
    uint64_t m_uFlags;
};

struct Node {
    uint8_t field00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphGeometries_lambda_aac01282(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (BSGeometry* pgeom = apAVObject->IsGeometry()) {
            pgeom->m_uFlags |= 0x100000;
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_aac01282(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aac01282

// @f4 0x1402babf0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSDismember_lambda_c4d368fb_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsGeometry()) {
            econtrol = BSDismember_lambda_c4d368fb_operator_call(visitor, leaf);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb

// @f4 0x1402bacb0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSDismember_lambda_d62e5c9d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSDismember_lambda_d62e5c9d_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d

// @f4 0x1402bad70  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSDismember_lambda_d67a0c70_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSDismember_lambda_d67a0c70_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70

// @f4 0x1402bae30  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSDismember_lambda_a2c6cc6d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSDismember_lambda_a2c6cc6d_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d

// @f4 0x1402baef0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e74b430e {
class NiNode;
class NiSwitchNode;
class BSGeometry;
class NiRTTI;


class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// NiObjectNET (0x10-0x27) and NiAVObject (0x28-0x11F) fields; this function reads none of them.
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAVObject : public NiObject {
public:
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    NiCollisionObject* m_spCollisionObject;
    void* m_uFlags;
    void* uiUserData;
    void* pUnknown118;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSSkin {
class Instance {
public:
    void MakeBonesReal();
};
} // namespace BSSkin

class BSGeometry : public NiAVObject {
public:
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    NiPointer<BSSkin::Instance> spSkinInstance;
};

namespace BSVisit {

enum BSVisitControl {
    BS_VISIT_CONTINUE = 0,
    BS_VISIT_STOP = 1,
};

// <lambda_e74b430e2a980466f22f9ed28213d61e> (BSDismember.cpp): makes the bones of every skinned geometry real.
struct MakeBonesRealVisitor {
    BSVisitControl operator()(BSGeometry* apGeometry) const {
        if (apGeometry->spSkinInstance) {
            apGeometry->spSkinInstance->MakeBonesReal();
        }
        return BS_VISIT_CONTINUE;
    }
};

// BSVisit::TraverseScenegraphGeometries<<lambda_e74b430e2a980466f22f9ed28213d61e> >
// src: PC_PDB_2019 0x1402baef0
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const MakeBonesRealVisitor& visitor) {
    BSVisitControl econtrol = BS_VISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pgeom = apAVObject->IsGeometry();
        if (pgeom) {
            econtrol = visitor(pgeom);
        } else {
            NiNode* pnode = apAVObject->IsNode();
            if (pnode) {
                const unsigned int icount = pnode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < icount && econtrol != BS_VISIT_STOP; ++i) {
                    econtrol = TraverseScenegraphGeometries(pnode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
    }
    return econtrol;
}

} // namespace BSVisit
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e74b430e

// @f4 0x1402bafc0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSDismember_lambda_ecf340cc_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsGeometry()) {
            econtrol = BSDismember_lambda_ecf340cc_operator_call(visitor, leaf);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc

// @f4 0x1402bb080  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSDismember_lambda_0f436a40_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            econtrol = BSDismember_lambda_0f436a40_operator_call(visitor, child);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int icount = owner->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    NiAVObject* item = owner->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40

// @f4 0x1402bb160  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_39606f33 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSDismember_lambda_39606f33_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            econtrol = BSDismember_lambda_39606f33_operator_call(visitor, child);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int icount = owner->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    NiAVObject* item = owner->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_39606f33

// @f4 0x1402bb240  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a {
class NiNode;

class NiCollisionObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void* GetWorldObject();
};

// The functor run on every collision object of the tree.
struct CollisionVisitor {
    int BSDismember_lambda_96b1420a_operator_call(NiCollisionObject* collision);
};

enum VisitControl {
    kVisitContinue,
    kVisitStop,
    kVisitSkipChildren
};

class NiAVObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() const {
        return *reinterpret_cast<NiCollisionObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100);
    }
};

// The child array of a node.
struct NiChildArray {
    const void* const* vtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;

    NiAVObject* GetAt(uint32_t index) const { return data[index]; }
};

class NiNode : public NiAVObject {
public:
    const NiChildArray& GetChildren() const {
        return *reinterpret_cast<const NiChildArray*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
    }
};

// Visits the collision objects of a scene graph, depth first, until the visitor stops it.
int BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(NiAVObject* apAVObject, CollisionVisitor& visitor) {
    int econtrol = kVisitContinue;
    if (apAVObject) {
        NiCollisionObject* pcolObj = apAVObject->GetCollisionObject();
        if (pcolObj && pcolObj->GetWorldObject())
            econtrol = visitor.BSDismember_lambda_96b1420a_operator_call(pcolObj);
        if (econtrol == kVisitSkipChildren)
            econtrol = kVisitContinue;
        else {
            NiNode* pnode = apAVObject->IsNode();
            if (pnode) {
                uint32_t icount = pnode->GetChildren().size;
                for (uint32_t i = 0; i < icount && econtrol != kVisitStop; ++i)
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(pnode->GetChildren().GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a

// @f4 0x1402bb320  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60 {
struct hknpBody
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t m_flags;
    uint16_t unk44;
    uint16_t layer;
};

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void* GetBody();
};

hknpBody* bhkNPCollisionObject_AccessBody(NiCollisionObject* object);

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() { return *reinterpret_cast<NiCollisionObject**>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

class NiNode : public NiAVObject
{
public:
    NiAVObject** GetChildren() { return *reinterpret_cast<NiAVObject***>(reinterpret_cast<uint8_t*>(this) + 0x128); }

    uint16_t GetChildCount() { return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x132); }
};

struct LayerVisitor
{
    uint32_t* headGroup;
};

// Clears flag 0x10000000 on every body in the tree whose layer differs from the visitor's; returns 1 to stop.
int BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(NiAVObject* apAVObject, LayerVisitor* visitor)
{
    uint32_t i = 0;
    int econtrol = 0;
    if (apAVObject)
    {
        NiCollisionObject* pcolObj = apAVObject->GetCollisionObject();
        if (pcolObj && pcolObj->GetBody())
        {
            hknpBody* body = bhkNPCollisionObject_AccessBody(pcolObj);
            if (body && body->layer != *visitor->headGroup)
                body->m_flags &= ~0x10000000u;
        }
        NiNode* pnode = apAVObject->IsNode();
        if (pnode)
        {
            uint32_t icount = pnode->GetChildCount();
            for (; i < icount; ++i)
            {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->GetChildren()[i];
                econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60

// @f4 0x1402bb400  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_452de65a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSDismember_lambda_452de65a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_452de65a(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->queryChild(pcolObj)) {
            econtrol = BSDismember_lambda_452de65a_operator_call(visitor, pcolObj);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            Node* pnode = apAVObject->vtable->getOwner(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    Node* item = pnode->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_452de65a(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_452de65a

// @f4 0x1402bb4e0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3 {
// BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3: walks a scene graph depth first. Each node is handed to BSDismember_lambda_9a7bc4a3_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** m_pBase;
    uint8_t unknown010[0x2];
    uint16_t m_usSize;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray m_kChildren;
};


uint32_t BSDismember_lambda_9a7bc4a3_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* pnode = ap3D->IsNode();
        if (pnode)
        {
            result = BSDismember_lambda_9a7bc4a3_operator_call(visitor, pnode);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t icount = pnode->m_kChildren.m_usSize;
                for (uint32_t i = 0; i < icount && result != 1; ++i)
                {
                    NiAVObject* pthing = pnode->m_kChildren.m_pBase[i];
                    if (pthing)
                        result = BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(pthing, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3

// @f4 0x1402bb5a0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37 {
// BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37: walks a scene graph depth first. Each node is handed to BSDismember_lambda_9eb2dc37_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** m_pBase;
    uint8_t unknown010[0x2];
    uint16_t m_usSize;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray m_kChildren;
};


uint32_t BSDismember_lambda_9eb2dc37_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* pnode = ap3D->IsNode();
        if (pnode)
        {
            result = BSDismember_lambda_9eb2dc37_operator_call(visitor, pnode);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t icount = pnode->m_kChildren.m_usSize;
                for (uint32_t i = 0; i < icount && result != 1; ++i)
                {
                    NiAVObject* pthing = pnode->m_kChildren.m_pBase[i];
                    if (pthing)
                        result = BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(pthing, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37

// @f4 0x1402bb7a0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiNode_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class BSScrapArray_NiNode_ptr {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSScrapArray_NiNode_ptr* BSScrapArray_NiNode_ctor();
};

extern void BSTArrayBase_ctor(void*);

BSScrapArray_NiNode_ptr* BSScrapArray_NiNode_ptr::BSScrapArray_NiNode_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiNode_ctor

// @f4 0x1402bb7d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_ctor

// @f4 0x1402bb7f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class BSTArray_NiNode_ptr_BSScrapArrayAllocator {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSTArray_NiNode_ptr_BSScrapArrayAllocator* BSTArray_NiNode_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

BSTArray_NiNode_ptr_BSScrapArrayAllocator* BSTArray_NiNode_ptr_BSScrapArrayAllocator::BSTArray_NiNode_BSScrapArrayAllocator_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_ctor

// @f4 0x1402bb820  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSDismember {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0xc0);
    return fields;
}
}   // namespace ns_BSTArray_ctor_BSDismember

// @f4 0x1402bb880  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_ctor

// @f4 0x1402bb930  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_NiPointer {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_NiPointer(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_NiPointer

// @f4 0x1402bb980  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSDismember {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSDismember(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSDismember

// @f4 0x1402bb9d0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_NiPointer {
struct ScratchAllocator
{
    void* pScrapHeap;
};

struct ScratchBlock
{
    ScratchBlock*& Next()
    {
        return *reinterpret_cast<ScratchBlock**>(reinterpret_cast<uint8_t*>(this) + 0x30);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

void BSTObjectArenaScrapAllocBase_ctor(ScratchAllocator* allocator);
ScratchBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchAllocator* allocator, uint32_t bytes);

struct ScratchBuffer
{
    ScratchAllocator allocator;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    ScratchBlock* pRoot;
    ScratchBlock* pAvailNodes;

    ScratchBuffer();
    ScratchBuffer* BSTBTreePolicy_ctor_NiPointer();
};

inline ScratchBuffer::ScratchBuffer()
{
    BSTObjectArenaScrapAllocBase_ctor(&allocator);
    uiAllocatedSize = 6;
    uiActiveEntry = 0;
    pRoot = 0;
    pAvailNodes = 0;
    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(&allocator, 0x80);
    block->UsedCount() = 0;
    block->Next() = 0;
    pRoot = block;
}

ScratchBuffer* ScratchBuffer::BSTBTreePolicy_ctor_NiPointer()
{
    this->ScratchBuffer::ScratchBuffer();
    return this;
}
}   // namespace ns_BSTBTreePolicy_ctor_NiPointer

// @f4 0x1402bba20  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSDismember {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSDismember(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSDismember

// @f4 0x1402bbad0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_bhkNPCollisionObject {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_bhkNPCollisionObject(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_bhkNPCollisionObject

// @f4 0x1402bbb20  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSDismember {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSDismember(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSDismember

// @f4 0x1402bbbf0  bscore/bstpoint3.h:36
uint64_t BSTPoint3_float_BSTPointDefaultOps_float_ctor(uint64_t value)
{
    return value;
}

// @f4 0x1402bbc00  bscore/bstpointbase.h:36
struct S { float x; float y; float z; };
S* BSTPoint3Base_float_ctor_BSDismember(S* self, float ax, float ay, float az)
{
    self->x = ax;
    self->y = ay;
    self->z = az;
    return self;
}

// @f4 0x1402bbc20  bscore/bstpointbase.h:35
// Returns the object itself.
void* BSTPoint3Base_float_ctor_BSDismember_2(void* self) { return self; }

// @f4 0x1402bbc30  bscore/BSTScatterTable.h:1591
namespace ns_BSTScatterTable_ctor_FinalizeDismembermentData {
struct TableSentinel;
// The marker that ends every chain of an empty table.
extern const TableSentinel BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct BSTScatterTable {
    BSTScatterTable* BSTScatterTable_ctor_FinalizeDismembermentData();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const TableSentinel* pTerminator;
    uint64_t unk18;
    void* pTable;
};

// Sets the table up empty and returns it.
BSTScatterTable* BSTScatterTable::BSTScatterTable_ctor_FinalizeDismembermentData()
{
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    pTerminator = &BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
    pTable = 0;
    return this;
}
}   // namespace ns_BSTScatterTable_ctor_FinalizeDismembermentData

// @f4 0x1402bbc50  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_FinalizeDismembermentData {
extern uint8_t BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
// src: reasoned — initializes empty string-buffer storage and its default data
// pointer.
void *InitializeDefaultStringBuffer(void *buffer) {
  uint8_t *data = static_cast<uint8_t *>(buffer);
  *reinterpret_cast<uint64_t *>(data + 4) = 0;
  *reinterpret_cast<uint32_t *>(data + 0xC) = 0;
  *reinterpret_cast<void **>(data + 0x10) = &BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
  *reinterpret_cast<uint64_t *>(data + 0x20) = 0;
  return buffer;
}
}   // namespace ns_BSTScatterTableBase_ctor_FinalizeDismembermentData

// @f4 0x1402bbc70  shared/misc/handletypes.h:141
// src: PDB 1.10.155 name BSTScatterTableDefaultKVStorage::BSTScatterTableDefaultKVStorage; description (ours): initializes two fields from separate caller-provided inputs.
uint8_t* BSTScatterTableDefaultKVStorage_BSPointerHandle_TESObjectREFR_FinalizeDismembermentData_ptr_ctor(uint8_t* fields, const uint32_t* aKey, const uint64_t* aValue) {
    *reinterpret_cast<uint32_t*>(fields + 0) = aKey[0];
    *reinterpret_cast<uint64_t*>(fields + 8) = aValue[0];
    return fields;
}

// @f4 0x1402bbc80  bscore/BSTScatterTable.h:70
// src: PDB 1.10.155 name BSTScatterTableEntry::BSTScatterTableEntry; description (ours): initializes one value field and the fields supplied through both input pointers.
uint8_t* BSTScatterTableEntry_BSPointerHandle_TESObjectREFR_FinalizeDismembermentData_ptr_ctor(uint8_t* fields, uintptr_t apNext, const uint32_t* aKey, const uintptr_t* aValue) {
    *reinterpret_cast<uint32_t*>(fields + 0) = aKey[0];
    const uintptr_t extra = aValue[0];
    *reinterpret_cast<uint64_t*>(fields + 16) = apNext;
    *reinterpret_cast<uint64_t*>(fields + 8) = extra;
    return fields;
}

// @f4 0x1402bbca0  bscore/BSTScatterTable.h:1660
// Returns the object itself.
void* BSTScatterTableHeapAllocator_ctor(void* self) { return self; }

// @f4 0x1402bbcb0  bscore/BSTScatterTable.h:726
namespace ns_BSTScatterTableKernel_ctor_BSPointerHandle {
#pragma pack(push, 1)
struct BSTScatterTableKernel
{
	char pad00[0x4];
	unsigned __int64 u4;
	unsigned int uiLastFree;
	void** pTerminator;
};
#pragma pack(pop)
extern void* BSTScatterTableKernel_deadbeef_FinalizeDismembermentData[];

BSTScatterTableKernel* BSTScatterTableKernel_ctor_BSPointerHandle(BSTScatterTableKernel* apThis)
{
	apThis->u4 = 0;
	apThis->uiLastFree = 0;
	apThis->pTerminator = BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
	return apThis;
}
}   // namespace ns_BSTScatterTableKernel_ctor_BSPointerHandle

// @f4 0x1402bbcd0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_NiPointer_bhkNPCollisionObject_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_NiPointer_bhkNPCollisionObject_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_NiPointer_bhkNPCollisionObject_ctor

// @f4 0x1402bbe30  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char QueueA[0x800];
    uint32_t uiQueueStart;
    char unknown804[0x7c];
    uint32_t uiQueueFetched;
    char unknown884[0x7c];
    uint32_t uiQueueEnd;
    char unknown904[0x7c];
    uint32_t uiQueueAlloced;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDismembermentManager();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDismembermentManager()
{
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return this;
}

// @f4 0x1402bbe70  bscore/bstalignedheaparrayallocator.h:118
namespace ns_BSTAlignedHeapArrayAllocator_Allocator_ctor {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedHeapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedHeapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_Allocator_ctor

// @f4 0x1402bbec0  shared/tempeffects/BSDismember.h:491
namespace ns_BSDismembermentExtraData_ctor {
uint64_t NiExtraData_ctor();
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t NiExtraData_SetName(uint64_t, uint64_t);

extern unsigned char BSDismembermentExtraData_vftable[];
extern unsigned char BSDismembermentExtraData_sTag[];

uint64_t BSDismembermentExtraData_ctor(uint64_t self)
{
    NiExtraData_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSDismembermentExtraData_vftable);
    uint64_t loopValue1 = self + 0x18;
    uint32_t loopValue2 = 15;
    do {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    NiExtraData_SetName(self, reinterpret_cast<uintptr_t>(BSDismembermentExtraData_sTag));
    return self;
}
}   // namespace ns_BSDismembermentExtraData_ctor

// @f4 0x1402bbf30  bsshader/BSShaderMaterial.h:119
namespace ns_BSShaderMaterialExtraData_ctor {
struct StringPoolEntry;

struct NiExtraData {
    const void* dispatch;
    uint32_t refCount;
    BSFixedString name;
};

struct BSShaderMaterialExtraData : NiExtraData {
    void* pSecondaryMaterial;
};

extern const void* const BSShaderMaterialExtraData_vftable[];
extern BSFixedString BSShaderMaterialExtraData_TagS;
NiExtraData* NiExtraData_ctor(NiExtraData* data);
void NiExtraData_SetName(NiExtraData* data, const BSFixedString& name);

// RTTI: BSShaderMaterialExtraData.
extern "C" BSShaderMaterialExtraData* BSShaderMaterialExtraData_ctor(BSShaderMaterialExtraData* data, BSShaderMaterial* apShaderMaterial)
{
    NiExtraData_ctor(data);
    data->dispatch = BSShaderMaterialExtraData_vftable;
    data->pSecondaryMaterial = apShaderMaterial;
    NiExtraData_SetName(data, BSShaderMaterialExtraData_TagS);
    return data;
}
}   // namespace ns_BSShaderMaterialExtraData_ctor

// @f4 0x1402bbf90  shared/tempeffects/BSDismember.cpp:198
namespace ns_BSDismember_BoneMapEntry_ctor {
void BSFixedString_ctor_2(void* apThis);

void* BSDismember_BoneMapEntry_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace ns_BSDismember_BoneMapEntry_ctor

// @f4 0x1402bbfb0  shared/tempeffects/BSDismember.cpp:196
namespace ns_BSDismember_BoneMapEntry_ctor_2 {
void BSFixedString_ctor_char(void*, int);

void* BSDismember_BoneMapEntry_ctor_2(void* apArg1)
{
    BSFixedString_ctor_char(apArg1, 0);
    return apArg1;
}
}   // namespace ns_BSDismember_BoneMapEntry_ctor_2

// @f4 0x1402bc0a0  bscore/bstbtree.h:135
namespace ns_BSTBTreePolicy_EntryAccum_ctor_uint {
uint64_t BSFixedString_ctor_char(uint64_t, uint32_t);

uint64_t BSTBTreePolicy_EntryAccum_ctor_uint(uint64_t self)
{
    BSFixedString_ctor_char(self, 0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_uint

// @f4 0x1402bc330
namespace ns_BSDismember_SeveredLimbData_ctor {
struct SeveredLimbData
{
	volatile unsigned __int64 spLimb;
	char pad08[0x44];
	volatile unsigned int kSharedBoneXForm_m_fScale;
	char pad50[0x3c];
	volatile unsigned int kOriginOffset_m_fScale;
};


SeveredLimbData* BSDismember_SeveredLimbData_ctor(SeveredLimbData* apThis)
{
	apThis->kSharedBoneXForm_m_fScale = 0x3f800000;
	apThis->spLimb = 0;
	apThis->kOriginOffset_m_fScale = 0x3f800000;
	return apThis;
}
}   // namespace ns_BSDismember_SeveredLimbData_ctor

// @f4 0x1402bc350  Havok/common/base/math/quaternion/hkQuaternionf.h:60
// Returns the object itself.
void* hkQuaternionf_ctor_BSDismember(void* self) { return self; }

// @f4 0x1402bc360  Havok/common/base/math/matrix/hkTransformf.inl:71
namespace ns_hkTransformf_ctor {
struct hkTransformf;
void hkRotationf_set(hkTransformf* object, void* arg, const __m128* position);

// Reasoned: sets the position (0x30) then finishes the setup.
struct hkTransformf
{
    hkTransformf* hkTransformf_ctor(void* arg, const __m128* position);

    uint8_t unk00[0x30];
    __m128  m_translation; // 0x30
};

hkTransformf* hkTransformf::hkTransformf_ctor(void* q, const __m128* t)
{
    m_translation = *t;
    hkRotationf_set(this, q, t);
    return this;
}
}   // namespace ns_hkTransformf_ctor

// @f4 0x1402bc390
namespace ns_BSScrapArray_NiNode_dtor {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NiNode_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiNodePtrArrayScrap::BSScrapArray_NiNode_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NiNode_dtor

// @f4 0x1402bc3c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_DismemberCSDataPtrArray::BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor

// @f4 0x1402bc400  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_dtor {
struct BSTArray_NiNode_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_NiNode_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_NiNode_ptr_BSScrapArrayAllocator::BSTArray_NiNode_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_dtor

// @f4 0x1402bc430  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSDismember {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void Unused();
    virtual void DeleteThis();         // vtable slot 1
    long m_uiRefCount;                  // 0x08
};

struct Element
{
    NiRefObject* object;   // 0x00
    char pad[0xb8];

    ~Element() throw()
    {
        NiRefObject* obj = object;
        if (obj && AtomicDecrement(&obj->m_uiRefCount) == 0)
            obj->DeleteThis();
    }
};

class Allocator_BSTAlignedHeapArrayAllocatorBase_dtor
{
public:
    ~Allocator_BSTAlignedHeapArrayAllocatorBase_dtor() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct Base_BSTArrayBase_dtor : public BSTArrayBase
{
    ~Base_BSTArrayBase_dtor() throw();
};

class RefArray_BSTArray_dtor_BSDismember : public Allocator_BSTAlignedHeapArrayAllocatorBase_dtor, public Base_BSTArrayBase_dtor
{
public:
    ~RefArray_BSTArray_dtor_BSDismember() throw();
};

RefArray_BSTArray_dtor_BSDismember::~RefArray_BSTArray_dtor_BSDismember() throw()
{
    Element* entry = static_cast<Element*>(data);
    if (entry)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                entry->~Element();
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_dtor_BSDismember

// @f4 0x1402bc4b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor {
struct NiPointer_BSSubIndexTriShape { RefBase* m_pObject; };

struct BSTArray_NiPointer_BSSubIndexTriShape {
    NiPointer_BSSubIndexTriShape* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_BSSubIndexTriShape::BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor() {
    NiPointer_BSSubIndexTriShape* p = pBuffer;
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
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x1402bc690  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSDismember {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct Node {
    BSFixedString Entries[6];
    void* pNodes[7];
    uint32_t uiUsedEntries;
};

struct FreeNode {
    uint64_t pad[6];
    FreeNode* next;
};

class BSTBTreePolicy {
public:
    void Clear();
    uint64_t pad0;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    FreeNode* pAvailNodes;
};

void BSTBTreePolicy_ClearNode_BSDismember(BSTBTreePolicy* t, void** child, uint32_t* out, bool flag);
void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* t, void* node);
void BSTObjectArenaScrapAllocBase_dtor(BSTBTreePolicy* t);

void BSTBTreePolicy::Clear()
{
    Node* r = pRoot;
    if (r) {
        uint32_t c = r->uiUsedEntries;
        if (c) {
            void** child = r->pNodes;
            BSFixedString* key = r->Entries;
            uint32_t out;
            do {
                BSTBTreePolicy_ClearNode_BSDismember(this, child, &out, true);
                key->~BSFixedString();
                ++child;
                ++key;
                --c;
            } while (c);
            BSTBTreePolicy_ClearNode_BSDismember(this, child, &out, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        uiAllocatedSize -= 6;
    }
    (&pRoot)[0] = nullptr;
    for (FreeNode* fn = pAvailNodes; fn; ) {
        FreeNode* cur = fn;
        fn = fn->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
    }
    uiActiveEntry = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSDismember

// @f4 0x1402bc7a0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_NiAVObject {


// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1402bc7a0
template <>
BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_NiAVObject

// @f4 0x1402bc8b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor {
struct Slot56 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page {
    Slot56 cBuffer[0x380 / 0x38];
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pNext;
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16 {
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pHead;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page** ppTail;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pCurr;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pAvail;
    Slot56* pCurrAddPos;
    Slot56* pCurrHeadPos;
    uint32_t Size;

    void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* blk);
    inline void pop_block() {
        BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* blk = pHead;
        BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* next = blk->pNext;
        if (blk == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaHeapAlloc_Deallocate(blk);
        pHead = next;
    }
    void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16::BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor() {
    while (Size != 0) {
        ++pCurrHeadPos;
        Slot56* end = reinterpret_cast<Slot56*>(&pHead->pNext);
        if (pCurrHeadPos >= end) {
            BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* next = *reinterpret_cast<BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page**>(end);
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
        BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* next = pHead->pNext;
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
        BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* next = pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(pAvail);
        pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor

// @f4 0x1402bc9b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_dtor {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[16];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16::ReleaseHeadPage(bool freeMem) {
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16* q) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 16) {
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
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_dtor

// @f4 0x1402bcad0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_FinalizeDismembermentData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSTScatterTableEntry
{
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};
void BSTScatterTableKernel_NoOpFunctor_FinalizeDismembermentData(const uint32_t* key, void** value);

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    BSTScatterTableEntry* endMarker;
    void* allocator;
    BSTScatterTableEntry* entries;

    void BSTScatterTableBase_dtor_FinalizeDismembermentData();
};

inline void FreeTableEntries(BSTScatterTableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor_FinalizeDismembermentData()
{
    BSTScatterTableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                uint32_t key = entry->Key;
                BSTScatterTableKernel_NoOpFunctor_FinalizeDismembermentData(&key, &entry->Value);
                entry->pNext = 0;
            }
            ++entry;
        }
        FreeTableEntries(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_FinalizeDismembermentData

// @f4 0x1402bcc70
extern "C" void BSTAlignedHeapArrayAllocatorBase_dtor(void* self);
// src: PC_PDB_2019 0x1402bcc70
void BSTAlignedHeapArrayAllocator_Allocator_dtor(void* self) { BSTAlignedHeapArrayAllocatorBase_dtor(self); }

// @f4 0x1402bcc80  bscore/bstalignedheaparrayallocator.h:83
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_dtor {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = BSTArrayBase_IAllocatorFunctor_vftable;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_dtor

// @f4 0x1402bcc90  shared/tempeffects/BSDismember.h:492
namespace ns_BSDismembermentExtraData_dtor {
extern "C" void BSTArrayBase_dtor(void* base);        // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_Deallocate(void* allocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern "C" void NiExtraData_dtor(void* object);      // NiExtraData::~NiExtraData

struct NiAVObject {
    virtual void unk00();
    virtual void Release();
    volatile long refCount;  // 0x08
};

struct LimbArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

class BSDismembermentExtraData {
public:
    virtual ~BSDismembermentExtraData();  // src: PC_PDB_2019 0x1402bcc90
    char basePad[0x10];                   // vftable at 0, NiExtraData part up to 0x18
    LimbArray LimbObjectsA[16];        // 0x18, 16 * 0x18
};

// src: PC_PDB_2019 0x1402bcc90
BSDismembermentExtraData::~BSDismembermentExtraData()
{
    LimbArray* array = LimbObjectsA + 16;
    int index = 15;

    do {
        --array;
        NiAVObject** buffer = static_cast<NiAVObject**>(array->allocator.data);

        if (buffer != nullptr) {
            uint32_t count = array->base.size;
            if (count != 0) {
                uint64_t i = count;
                do {
                    NiAVObject* object = *buffer;
                    if (object != nullptr) {
                        uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    ++buffer;
                } while (--i != 0);
            }
            BSTArrayHeapAllocator_Deallocate(&array->allocator);
            array->base.size = 0;
        }

        BSTArrayBase_dtor(&array->base);
        BSTArrayHeapAllocator_dtor(&array->allocator);
    } while (--index >= 0);

    NiExtraData_dtor(this);
}
}   // namespace ns_BSDismembermentExtraData_dtor

// @f4 0x1402bcd50  bsshader/BSShaderMaterial.h:125
namespace ns_BSShaderMaterialExtraData_dtor {
extern "C" void* BSShaderMaterialExtraData_vftable;
extern "C" void NiExtraData_dtor(void* self);

struct BSShaderMaterialExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t m_kName_pData;
    BSShaderMaterial* pSecondaryMaterial;
};

extern "C" void BSShaderMaterialExtraData_dtor(BSShaderMaterialExtraData* self)
{
    self->vtable = &BSShaderMaterialExtraData_vftable;
    void* p = self->pSecondaryMaterial;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Deleter)(void*, int);
        Deleter fn = reinterpret_cast<Deleter>(vtbl[0]);
        fn(p, 1);
    }
    self->pSecondaryMaterial = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace ns_BSShaderMaterialExtraData_dtor

// @f4 0x1402bd0f0
namespace ns_BSDismember_SeveredLimbData_dtor {
// A reference-counted object that deletes itself through its second virtual function.
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

// A counted reference; dropping the last one deletes the object.
struct BSDismember_SeveredLimbData {
    ~BSDismember_SeveredLimbData();

    NiRefObject* spLimb;
};

BSDismember_SeveredLimbData::~BSDismember_SeveredLimbData()
{
    NiRefObject* released = spLimb;
    if (released && _InterlockedDecrement(&released->m_uiRefCount) == 0)
        released->DeleteThis();
}
}   // namespace ns_BSDismember_SeveredLimbData_dtor

// @f4 0x1402bd110
namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_operator_assign {
struct TargetStruct
{
    float x;
    float y;
    float z;
};

extern "C" TargetStruct* BSTPoint3_float_BSTPointDefaultOps_float_operator_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;

    return dest;
}
}   // namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_operator_assign

// @f4 0x1402bd130  bscore/bstpointbase.inl:43
namespace ns_BSTPoint3Base_float_operator_assign {
struct TargetStruct
{
    float x;
    float y;
    float z;
};

extern "C" TargetStruct* BSTPoint3Base_float_operator_assign(TargetStruct* dest, TargetStruct* arPointBase)
{
    dest->x = arPointBase->x;
    dest->y = arPointBase->y;
    dest->z = arPointBase->z;

    return dest;
}
}   // namespace ns_BSTPoint3Base_float_operator_assign

// @f4 0x1402bd150  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSShaderTextureSet_operator_assign_BSDismember(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1402bd190  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_BSDismember {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

struct NiPointer_BSSubIndexTriShape {
    NiRefObject* m_pObject;

    NiPointer_BSSubIndexTriShape& NiPointer_BSSubIndexTriShape_operator_assign_BSDismember(const NiPointer_BSSubIndexTriShape& source);
};

NiPointer_BSSubIndexTriShape& NiPointer_BSSubIndexTriShape::NiPointer_BSSubIndexTriShape_operator_assign_BSDismember(const NiPointer_BSSubIndexTriShape& arPtr)
{
    NiRefObject* replacement = arPtr.m_pObject;
    NiRefObject* ptmp = m_pObject;
    if (ptmp != replacement) {
        if (replacement)
            _InterlockedIncrement(&replacement->m_uiRefCount);
        m_pObject = replacement;
        if (ptmp && _InterlockedDecrement(&ptmp->m_uiRefCount) == 0)
            ptmp->DeleteThis();
    }
    return *this;
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_BSDismember

// @f4 0x1402bd1d0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSSubIndexTriShape_operator_assign_BSDismember_2(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x1402bd210  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_bhkNPCollisionObject_operator_assign_BSDismember(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1402bd270  shared/tempeffects/BSDismember.cpp:202
namespace ns_BSDismember_BoneMapEntry_operator_assign {
void BSFixedString_operator_assign(void* apThis);

void* BSDismember_BoneMapEntry_operator_assign(void* apThis)
{
	BSFixedString_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_BSDismember_BoneMapEntry_operator_assign

// @f4 0x1402bd290  bscore/bstscrapset.h:33
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** BSTScrapSet_Entry_operator_assign_NiPointer(OwnedRef** destination, OwnedRef* const* arRhs) {
    auto next = *arRhs;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1402bd2d0  bscore/bstbtree.h:144
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_NiPointer {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_uiRefCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_uiRefCount;  // 08
};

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
// A reference-counted pointer and a pointer-sized value; BSTBTreePolicy_EntryAccum_operator_assign_NiPointer is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct BSTBTreePolicy_EntryAccum
{
	NiPointer<NiRefObject> Entry;  // 00
	void*                  pNode;   // 08

	BSTBTreePolicy_EntryAccum& BSTBTreePolicy_EntryAccum_operator_assign_NiPointer(const BSTBTreePolicy_EntryAccum& a_source);
};

BSTBTreePolicy_EntryAccum& BSTBTreePolicy_EntryAccum::BSTBTreePolicy_EntryAccum_operator_assign_NiPointer(const BSTBTreePolicy_EntryAccum& arRhs)
{
	NiRefObject* object = arRhs.Entry.m_object;
	NiRefObject* old = Entry.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_uiRefCount);
		}
		Entry.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	pNode = arRhs.pNode;
	return *this;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_NiPointer

// @f4 0x1402bd320  bscore/bstbtree.h:144
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_uint {
struct Node;
struct EntryAccum { char pad00[0x8]; Node* pNode; };   // the members used here

void BSFixedString_operator_assign(void*);
void* BSTBTreePolicy_EntryAccum_operator_assign_uint(EntryAccum* apArg1, EntryAccum* arRhs)
{
    BSFixedString_operator_assign(apArg1);
    void* value = arRhs->pNode;
    apArg1->pNode = reinterpret_cast<Node*>(value);
    return apArg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_uint

// @f4 0x1402bd440  gamebryo/corelibs/nimain/nismartpointer.h:125
BSGeometrySegmentData* NiPointer_BSGeometrySegmentData_operator_cast_BSGeometrySegmentData(const layout::NiPointer_BSGeometrySegmentData* object)
{
    return object->m_pObject;
}

// @f4 0x1402bd450  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t m_pObject;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet(Owner* p) { return p->m_pObject; }
}   // namespace ns_NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet

// @f4 0x1402bd460  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_VATSCommand {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pPtr;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_VATSCommand(Owner* p) { return p->pPtr; }
}   // namespace ns_BSTSmartPointer_operator_arrow_VATSCommand

// @f4 0x1402bd470  bscore/BSTObjectArena.h:511
namespace ns_BSTObjectArena_Iterator_operator_arrow_HavokBodySaveLoad {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pCurrPos;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_operator_arrow_HavokBodySaveLoad(Owner* p) { return p->pCurrPos; }
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_HavokBodySaveLoad

// @f4 0x1402bd480  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pCurrent;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul(Owner* p) { return p->pCurrent; }
}   // namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul

// @f4 0x1402bd490  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pCurrent;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_DismemberCSData_operator_mul(Owner* p) { return p->pCurrent; }
}   // namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_mul

// @f4 0x1402bd4a0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_NiNode_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pCurrent;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_NiNode_operator_mul(Owner* p) { return p->pCurrent; }
}   // namespace ns_BSTArrayIterator_NiNode_operator_mul

// @f4 0x1402bd4b0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pCurrent;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul(Owner* p) { return p->pCurrent; }
}   // namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul

// @f4 0x1402bd4c0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pCurrent;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul(Owner* p) { return p->pCurrent; }
}   // namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul

// @f4 0x1402bd4d0  bscore/BSTObjectArena.h:517
namespace ns_BSTObjectArena_Iterator_operator_mul_HavokBodySaveLoad {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pCurrPos;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_operator_mul_HavokBodySaveLoad(Owner* p) { return p->pCurrPos; }
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_HavokBodySaveLoad

// @f4 0x1402bd4e0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc {
struct Object {
    uintptr_t pCurrent;
};

uintptr_t BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc(Object* obj)
{
    obj->pCurrent += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc

// @f4 0x1402bd4f0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_inc {
struct Object {
    uintptr_t pCurrent;
};

uintptr_t BSTArrayIterator_BSDismember_DismemberCSData_operator_inc(Object* obj)
{
    obj->pCurrent += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_inc

// @f4 0x1402bd500  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_NiNode_operator_inc {
struct Object {
    uintptr_t pCurrent;
};

uintptr_t BSTArrayIterator_NiNode_operator_inc(Object* obj)
{
    obj->pCurrent += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiNode_operator_inc

// @f4 0x1402bd510  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc {
struct Object
{
    Object& BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object& Object::BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc()
{
    value += 0xc0;
    return *this;
}
}   // namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc

// @f4 0x1402bd520  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc {
struct Object {
    uintptr_t pCurrent;
};

uintptr_t BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc(Object* obj)
{
    obj->pCurrent += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc

// @f4 0x1402bd530  bscore/BSTObjectArena.h:491
// One block of a block chain; the next block follows the fixed-size payload.
// src: reasoned name (0x380-byte payload and a next link, as in BlockChain)
struct ChainBlock
{
    char cBuffer[0x380];   // 0x000
    ChainBlock* pNext;      // 0x380
};

// A walk position: the current element and the block that holds it.
// src: reasoned name (BlockChain iterator)
struct ChainCursor
{
    char* pCurrPos;             // 0x00
    ChainBlock* pCurrPage;     // 0x08
};

// Steps the cursor one element (0x38 bytes) forward, moving to the next block
// when the current one is exhausted.  src: reasoned name
ChainCursor* Advance(ChainCursor* cursor)
{
    ChainBlock* block = cursor->pCurrPage;
    cursor->pCurrPos += 0x38;
    if (cursor->pCurrPos >= (char*)&block->pNext)
    {
        cursor->pCurrPage = block->pNext;
        if (cursor->pCurrPage != 0)
            cursor->pCurrPos = (char*)cursor->pCurrPage;
    }
    return cursor;
}

// @f4 0x1402bd560  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy38ToBoundary700(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x38;
    const uintptr_t end = chunk + 0x700;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x1402bd590  bscore/BSTScatterTable.h:137
// Reasoned: a writer that stores a value through the pointer it holds (a visitor callback; always continues).
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData_Writer
{
    void** pValueStore;
    bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData(void* unused, void* const* arValue);
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData_Writer::BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData(void* unused, void* const* arValue)
{
    *pValueStore = *arValue;
    return true;
}

// @f4 0x1402bd5a0  bscore/bstbtree.h:113
// Always reports the same state value.
int BSTBTreePolicy_NoOpFunctor_operator_call_NiPointer()
{
    return BSContainer::Continue;
}

// @f4 0x1402bd5b0  bscore/bstbtree.h:113
// BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_uint_BSDismember_BSDismember: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_uint_BSDismember_BSDismember(void* self) { return BSContainer::Continue; }

// @f4 0x1402bd5c0  bscore/bstbtree.h:114
// Does nothing (an empty override or callback).
void BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_uint_BSDismember_BSDismember_2()
{
}

// @f4 0x1402bd5d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData

// @f4 0x1402bd620
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSTTuple_NiPointer_NiAVObject_bool_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
#endif

NiRefObject** BSTTuple_NiPointer_NiAVObject_bool_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTTuple_NiPointer_NiAVObject_bool_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd690
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor

// @f4 0x1402bd6e0
namespace ns_BSDismembermentExtraData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSDismembermentExtraData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismembermentExtraData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSDismembermentExtraData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDismembermentExtraData_scalar_deleting_dtor

// @f4 0x1402bd740
namespace ns_BSDismembermentLimbExtraData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSDismembermentLimbExtraData, vtable slot 0 is its scalar deleting destructor)
class BSDismembermentLimbExtraData
{
public:
	virtual ~BSDismembermentLimbExtraData() { NiExtraData_dtor(this); }

	void* BSDismembermentLimbExtraData_scalar_deleting_dtor(unsigned int flags);
};

void* BSDismembermentLimbExtraData::BSDismembermentLimbExtraData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSDismembermentLimbExtraData::~BSDismembermentLimbExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSDismembermentLimbExtraData_scalar_deleting_dtor

// @f4 0x1402bd7a0
namespace ns_BSShaderMaterialExtraData_scalar_deleting_dtor {
struct BSShaderMaterialExtraData;
struct BSShaderMaterial;

struct BSShaderMaterialExtraData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    BSShaderMaterial* pSecondaryMaterial; // +0x18
};

struct BSShaderMaterial
{
    virtual ~BSShaderMaterial();
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSShaderMaterialExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiExtraData_dtor(void*);

void* BSShaderMaterialExtraData_scalar_deleting_dtor(BSShaderMaterialExtraData* apArg1, int apArg2)
{
    apArg1->m0 = BSShaderMaterialExtraData_vftable;
    if (apArg1->pSecondaryMaterial != 0)
    {
        delete apArg1->pSecondaryMaterial;
    }
    apArg1->pSecondaryMaterial = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace ns_BSShaderMaterialExtraData_scalar_deleting_dtor

// @f4 0x1402bd820
namespace ns_BSDismember_BoneMapEntry_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismember_BoneMapEntry_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFixedString_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDismember_BoneMapEntry_scalar_deleting_dtor

// @f4 0x1402bd880
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSDismember_DismemberCSData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

void* BSDismember_DismemberCSData_scalar_deleting_dtor(layout::BSDismember_DismemberCSData* object, unsigned int flags)
{
    NiRefObject* referenced = reinterpret_cast<NiRefObject*>(object->pOriginalTri.m_pObject);
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSDismember_DismemberCSData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd8f0
namespace ns_BGSDismembermentManager_DismemberState_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSDismembermentManager_DismemberState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDismembermentManager_DismemberState_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSDismembermentManager_DismemberState_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSDismembermentManager_DismemberState_scalar_deleting_dtor

// @f4 0x1402bd950
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_NiPointer {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
#endif

NiRefObject** BSTScrapSet_Entry_scalar_deleting_dtor_NiPointer(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_NiPointer
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd9c0
namespace ns_FinalizeDismembermentData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void FinalizeDismembermentData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FinalizeDismembermentData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    FinalizeDismembermentData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_FinalizeDismembermentData_scalar_deleting_dtor

// @f4 0x1402bda20
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSDismember_SeveredLimbData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
#endif

NiRefObject** BSDismember_SeveredLimbData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSDismember_SeveredLimbData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bda90
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void VATSCommand_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VATSCommand_scalar_deleting_dtor(void* object, uint32_t flags)
{
    VATSCommand_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402bdb00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add {

class BSTArrayHeapAllocator
{
public:
    Form** entries;
    uint32_t capacity;
};

template<class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    explicit BSTArrayAllocatorFunctor(Allocator& source) : allocator(&source) {}

    virtual bool Allocate(uint32_t capacity, uint32_t elementSize);
    virtual bool Resize(uint32_t capacity, uint32_t preserveCount, uint32_t skipCount,
                        uint32_t copyOffset, uint32_t elementSize);

private:
    Allocator* allocator;
};

struct BSTArray_BSDismember_DismemberCSData_ptr : BSTArrayHeapAllocator
{
    uint32_t size;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add(BSTArray_BSDismember_DismemberCSData_ptr* array, Form* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(*array);
    const uint32_t iindex = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->capacity, sizeof(Form*));
    if (iindex != uint32_t(-1))
    {
        Form** slot = array->entries + iindex;
        if (slot)
            *slot = aValue;
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add

// @f4 0x1402bdb60  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_NiNode_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (iindex != uint32_t(-1))
    {
        new (array->elements + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Add

// @f4 0x1402bdbc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSDismember {
extern void BSTArray_ConstructItems_SeveredLimbData(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSizeC0(uint8_t* fields, const void* aValue) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t iindex = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
    if (iindex != UINT32_MAX) {
        BSTArray_ConstructItems_SeveredLimbData(fields, iindex, 1, aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSDismember

// @f4 0x1402bdc30  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_NiAVObject_bool {
struct RefHolder {
    void* ptr;
    uint8_t flag;
};

struct BSTTuple_NiPointer_NiAVObject_bool {
    void* First;
    uint8_t Second;
};

struct RefCounted {
    uint64_t unk00;
    uint32_t m_uiRefCount;
    uint32_t refCount;
};

struct BSTObjectArena {
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint64_t pCurrHeadPos;
    uint32_t Size;
};

RefHolder* BSTObjectArena_Reserve_NiAVObject(BSTObjectArena* container);

uint32_t BSTObjectArena_Add_NiAVObject_bool(BSTObjectArena* container, BSTTuple_NiPointer_NiAVObject_bool* arElem)
{
    RefHolder* holder = BSTObjectArena_Reserve_NiAVObject(container);
    if (holder) {
        holder->ptr = arElem->First;
        RefCounted* counted = (RefCounted*)arElem->First;
        if (counted)
            _InterlockedIncrement((long*)&counted->m_uiRefCount);
        holder->ptr = counted;
        holder->flag = arElem->Second;
    }
    return container->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject_bool

// @f4 0x1402bdc80  bscore/BSTObjectArena.h:176
#pragma push_macro("LocalBSTObjectArenaHeapAlloc")
#pragma push_macro("LocalBSTObjectArena")
#pragma push_macro("LocalHavokBodySaveLoad")
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add {
// addr: 0x1402bdc80
// src: public symbol PC_PDB_2019 0x1402bdc80
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Add
// Shared/TempEffects/BSDismember.cpp
// Reserves a slot in the arena, copy-constructs the element into it and
// returns the index of the new element.


#define LocalHavokBodySaveLoad HavokBodySaveLoad
struct HavokBodySaveLoad
{
    NiPoint3 Pos;              // +0x00
    NiQuaternion Rot;          // +0x0C
    NiPoint3 LinVel;           // +0x1C
    NiPoint3 AngVel;           // +0x28
    char cFlags;                         // +0x34
    bool bComponentWritten[3];           // +0x35

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

#define LocalBSTObjectArenaHeapAlloc BSTObjectArenaHeapAlloc
struct LocalBSTObjectArenaHeapAlloc
{
};

#define LocalBSTObjectArena BSTObjectArena
template <class T, class Alloc, int PageSize>
class LocalBSTObjectArena
{
    friend unsigned int BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add(LocalBSTObjectArena<HavokBodySaveLoad, LocalBSTObjectArenaHeapAlloc, 16>* apThis, const HavokBodySaveLoad& arElem);

private:
    void* Reserve();

    char pad00[0x20];       // +0x00
    char* pCurrAddPos;      // +0x20
    char* pCurrHeadPos;     // +0x28
    unsigned int Size;      // +0x30
};

typedef LocalBSTObjectArena<HavokBodySaveLoad, LocalBSTObjectArenaHeapAlloc, 16> Arena;

unsigned int BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add(Arena* apThis, const HavokBodySaveLoad& arElem)
{
    new (apThis->Reserve()) HavokBodySaveLoad(arElem);
    return apThis->Size - 1;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add
#pragma pop_macro("LocalBSTObjectArenaHeapAlloc")
#pragma pop_macro("LocalBSTObjectArena")
#pragma pop_macro("LocalHavokBodySaveLoad")

// @f4 0x1402bdd20  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BGSBodyPartDefs {
void* BSTObjectArena_Reserve_BGSBodyPartDefs(void*, void*);

int BSTObjectArena_Add_BGSBodyPartDefs(layout::BSTObjectArena_LIMB_ENUM* apArg1, void* arElem)
{
    void* result = BSTObjectArena_Reserve_BGSBodyPartDefs(apArg1, arElem);
    if (result != 0)
    {
        *(int*)result = *(int*)arElem;
    }
    int value = apArg1->Size;
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_Add_BGSBodyPartDefs

// @f4 0x1402bdd50  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[256];
    char pad800[0x80];
    volatile long uiQueueFetched;
    char pad884[0x7c];
    volatile long uiQueueEnd;
    char pad904[0x7c];
    volatile long uiQueueAlloced;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(BSTLocklessQueue_PtrMultiProdCons* ring, void* apElement)
{
    unsigned int i = ring->uiQueueAlloced;
    for (;;) {
        if (((ring->uiQueueFetched ^ (i + 1)) & 0xff) == 0) {
            Sleep(0);
            i = ring->uiQueueAlloced;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->uiQueueAlloced, i + 1, i) == i) {
            break;
        }
        i = ring->uiQueueAlloced;
    }
    ring->QueueA[i & 0xff] = apElement;
    unsigned int j = ring->uiQueueEnd;
    while (ring->QueueA[j & 0xff]) {
        if (ring->uiQueueEnd == ring->uiQueueAlloced) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->uiQueueEnd, j + 1, j) != j) {
            break;
        }
        j = ring->uiQueueEnd;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager

// @f4 0x1402bde10  shared/tempeffects/BSDismember.h:500
namespace ns_BSDismembermentExtraData_AddObjectForBodyPart {
// addr: 0x1402bde10
// src: reasoned from disassembly and shared BSTArray RTTI

struct NiAVObject { uint8_t pad[8]; long m_uiRefCount; };
struct Group : public BSTArrayHeapAllocator { BSTArrayBase base; };
    struct BSDismembermentExtraData { uint8_t pad[0x18]; Group groups[1];
    void AddObjectForBodyPart(int32_t limb, NiAVObject* obj);
};

void BSDismembermentExtraData::AddObjectForBodyPart(int32_t aeBodyPart, NiAVObject* apObject)
{
    Group* g = &groups[aeBodyPart];
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(g);
    uint32_t index = g->base.AddUninitialized(functor, g->capacity, 8);
    if (index != 0xffffffff) {
        NiAVObject** slot = (NiAVObject**)g->data + index;
        if (slot) {
            *slot = apObject;
            if (apObject) _InterlockedIncrement(&apObject->m_uiRefCount);
        }
    }
}
}   // namespace ns_BSDismembermentExtraData_AddObjectForBodyPart

// @f4 0x1402bde80  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSDismember(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x1402bdec0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_AddUninitialized {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1402bdf00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SeveredLimbData {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSizeC0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
}
}   // namespace ns_BSTArray_AddUninitialized_SeveredLimbData

// @f4 0x1402bdf40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSSubIndexTriShape {
struct NiPointerBSSubIndexTriShape;  // NiPointer<BSSubIndexTriShape>

// BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSSubIndexTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSSubIndexTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSSubIndexTriShape>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSSubIndexTriShape

// @f4 0x1402bdf80  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer {
struct bhkNPCollisionObject
{
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BindingSlots
{
    bhkNPCollisionObject* objects[6];
    void* contexts[7];
};

struct BSTBTreePolicy_EntryAccum
{
    bhkNPCollisionObject* Entry;
    void* pNode;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer(const BindingSlots& source, uint32_t index);
};

void BSTBTreePolicy_EntryAccum::BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer(const BindingSlots& apNode, uint32_t auiIndex)
{
    bhkNPCollisionObject* previous = Entry;
    if (previous && !_InterlockedDecrement(&previous->m_uiRefCount))
        previous->DeleteThis();

    memcpy_s(&Entry, sizeof(Entry), &apNode.objects[auiIndex], sizeof(Entry));
    pNode = apNode.contexts[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer

// @f4 0x1402bdfe0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember {
struct EntryPair
{
    uint64_t Entry;
    uint64_t pNode;
};

struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    uint64_t pNodes[7];
};

void BSFixedString_dtor(EntryPair* entry);

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember(EntryPair* entry, const BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    BSFixedString_dtor(entry);
    memcpy_s(&entry->Entry, sizeof(entry->Entry), &apNode->Entries[auiIndex], sizeof(entry->Entry));
    entry->pNode = apNode->pNodes[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember

// @f4 0x1402be030  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData

// @f4 0x1402be080  bscore/bstalignedheaparrayallocator.h:86
uint64_t BSTAlignedHeapArrayAllocatorBase_Allocate(uint64_t, uint8_t, uint32_t, uint32_t);

uint64_t BSTAlignedHeapArrayAllocator_AllocatorFunctor_Allocate(uint64_t self, uint64_t auiSize, uint64_t auiElemSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    return BSTAlignedHeapArrayAllocatorBase_Allocate(value1, 16, static_cast<uint32_t>(auiSize), static_cast<uint32_t>(auiElemSize));
}

// @f4 0x1402be1a0  bscore/BSTObjectArena.h:554
// src: PDB 1.10.155 name BSTObjectArena::Begin.
struct BlockIterator {
    char* current;
    void* block;

    BlockIterator(char* current, void* block) : current(current), block(block) {}
    BlockIterator(const BlockIterator& other) : current(other.current), block(other.block) {}
};

// A chain of fixed-size blocks; the last pointer of each block links to the next one.
struct BlockChain {
    void* pHead;
    void* ppTail;
    char* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;

    char* GetStart() const
    {
        char* at = pCurrAddPos;
        if (pCurr) {
            char** link = reinterpret_cast<char**>(pCurr + 0x380);
            if (at >= reinterpret_cast<char*>(link) && *link)
                at = *link;
        }
        return at;
    }

    BlockIterator Begin() const;
};

// description (ours): (returns the position of the chain's cursor, stepping into the next block at a block's end)
BlockIterator BlockChain::Begin() const
{
    return pCurrHeadPos == pCurrAddPos ? BlockIterator(GetStart(), 0)
                            : BlockIterator(pHead ? pCurrHeadPos : 0, pHead);
}

// @f4 0x1402be210  bscore/BSTObjectArena.h:554
// src: PDB 1.10.155 name BSTObjectArena::Begin; description (ours): constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_Begin(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x1402be290  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Clear {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_DismemberCSDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Clear

// @f4 0x1402be2c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_NiNode_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_NiNode_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Clear

// @f4 0x1402be2f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSDismember {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void Unused();
    virtual void DeleteThis();         // vtable slot 1
    long m_uiRefCount;                  // 0x08
};

struct BSDismember_SeveredLimbData
{
    NiRefObject* spLimb;   // 0x00
    char pad[0xb8];
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array) throw();

struct BSTArray
{
    void BSTArray_Clear_BSDismember(bool freeMemory);

    BSDismember_SeveredLimbData* pBuffer;        // 0x00
    char pad[8];
    uint32_t iSize;                  // 0x10
};

void BSTArray::BSTArray_Clear_BSDismember(bool abFreeMemory)
{
    BSDismember_SeveredLimbData* it = pBuffer;
    if (it) {
        uint32_t count = iSize;
        if (count) {
            for (uint64_t n = count; n; --n, ++it) {
                NiRefObject* obj = it->spLimb;
                if (obj && AtomicDecrement(&obj->m_uiRefCount) == 0)
                    obj->DeleteThis();
            }
        }
        if (abFreeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(this);
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSDismember

// @f4 0x1402be370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear {
struct NiPointer_BSSubIndexTriShape {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_BSSubIndexTriShape {
    NiPointer_BSSubIndexTriShape* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_BSSubIndexTriShape::BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    NiPointer_BSSubIndexTriShape* p = pBuffer;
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
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x1402be3f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_NiAVObject {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    uint64_t tailData[1];
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[16];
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(BSTObjectArena* q, bool abFreeMemory) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 16) {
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
}   // namespace ns_BSTObjectArena_Clear_NiAVObject

// @f4 0x1402be540  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear {
// addr: 0x1402be540
// src: reasoned name: pool clear / release

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page {
    uint8_t cBuffer[0x380];
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pNext;
};

// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>
struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc {
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* head;      // 0x00
    void* sentinel;           // 0x08
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* end;       // 0x10
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* freeList;  // 0x18
    char* pCurrAddPos;            // 0x20
    uint8_t* cursor;          // 0x28
    int32_t count;            // 0x30
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc* self, BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* item);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc* self, bool abFreeMemory)
{
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* node;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* next;

    while (self->count != 0) {
        node = self->head;
        self->cursor += 0x38;
        BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page** nextp = &node->pNext;
        if (self->cursor >= (uint8_t*)nextp) {
            next = *nextp;
            if (node == self->end) {
                self->pCurrAddPos = 0;
                self->cursor = 0;
                self->sentinel = self;
                self->end = 0;
            } else {
                self->cursor = (uint8_t*)next;
            }
            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(self, node);
            } else {
                *nextp = self->freeList;
                self->freeList = self->head;
            }
            self->head = next;
        }
        --self->count;
    }

    while (self->head != 0) {
        next = self->head->pNext;
        if (self->head == self->end) {
            self->pCurrAddPos = 0;
            self->cursor = 0;
            self->sentinel = self;
            self->end = 0;
        } else {
            self->cursor = (uint8_t*)next;
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(self, self->head);
        } else {
            self->head->pNext = self->freeList;
            self->freeList = self->head;
        }
        self->head = next;
    }

    self->end = 0;
    self->pCurrAddPos = 0;
    self->cursor = 0;
    self->sentinel = self;

    if (abFreeMemory && self->freeList != 0) {
        do {
            node = self->freeList;
            next = node->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(self, self->freeList);
            self->freeList = next;
        } while (self->freeList != 0);
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear

// @f4 0x1402be670  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Clear {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[16];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16::ReleaseHeadPage(bool freeMem) {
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16* q, bool abFreeMemory) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 16) {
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
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Clear

// @f4 0x1402be7c0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct BSTLocklessQueue_PtrMultiProdCons {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager();

    uint64_t         QueueA[0x100];  // 000
    Bucket buckets[4];    // 800
};

void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager()
{
    memset(QueueA, 0, sizeof(QueueA));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager

// @f4 0x1402be800  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTTuple_NiPointer_NiAVObject_16 {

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

// One 16-byte entry of the queue: a reference-counted pointer and an 8-byte value.
struct PointerQueueEntryE800
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08
};

// One page of the queue: 16 entries, then the link to the next page.
struct BSTObjectArena_Page
{
	PointerQueueEntryE800  cBuffer[16];  // 000
	BSTObjectArena_Page*  pNext;       // 100
};

struct BSTObjectArena;

void BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16(BSTObjectArena* a_queue, bool a_arg);

// A queue of 16-byte entries kept in pages; BSTObjectArena_ClearFront_BSTTuple_NiAVObject_16 drops the front entry.
struct BSTObjectArena
{
	BSTObjectArena_Page*  pHead;  // 00
	void*                  ppTail;        // 08
	void*                  pCurr;        // 10
	void*                  pAvail;        // 18
	void*                  pCurrAddPos;        // 20
	PointerQueueEntryE800* pCurrHeadPos;      // 28
	int                    Size;      // 30

	void BSTObjectArena_ClearFront_BSTTuple_NiAVObject_16(bool a_arg);
};

void BSTObjectArena::BSTObjectArena_ClearFront_BSTTuple_NiAVObject_16(bool abFreeMemory)
{
	pCurrHeadPos->m_object.Release();
	++pCurrHeadPos;
	if (pCurrHeadPos >= pHead->cBuffer + 16) {
		BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16(this, abFreeMemory);
	}
	--Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTTuple_NiPointer_NiAVObject_16

// @f4 0x1402be860  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront {
struct MessageSlot
{
    uint64_t payload[7];
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page
{
    MessageSlot cBuffer[16];
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pNext;
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16
{
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pHead;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page** ppTail;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pCurr;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pAvail;
    MessageSlot* pCurrAddPos;
    MessageSlot* pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16* queue, BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* block);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16* queue, bool abFreeMemory)
{
    ++queue->pCurrHeadPos;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* block = queue->pHead;
    if (queue->pCurrHeadPos >= block->cBuffer + 16)
    {
        BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* next = block->pNext;
        if (block == queue->pCurr)
        {
            queue->ppTail = &queue->pHead;
            queue->pCurrAddPos = 0;
            queue->pCurrHeadPos = 0;
            queue->pCurr = 0;
        }
        else
        {
            queue->pCurrHeadPos = next->cBuffer;
        }

        if (abFreeMemory)
        {
            BSTObjectArenaHeapAlloc_Deallocate(queue, block);
        }
        else
        {
            block->pNext = queue->pAvail;
            queue->pAvail = queue->pHead;
        }
        queue->pHead = next;
    }
    --queue->Size;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront

// @f4 0x1402be8f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
struct Page;
struct BSTObjectArena { Page* pHead; char pad08[0x20]; char* pCurrHeadPos; unsigned int Size; };   // the members used here

uint64_t BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16(BSTObjectArena*, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSTObjectArena_ClearFront_NiAVObject_BSTObjectArenaHeapAlloc_16(BSTObjectArena* self, uint8_t abFreeMemory)
{
    const uint64_t value101 = reinterpret_cast<uint64_t>(self->pCurrHeadPos);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<NiRefObject*>(value201)->DeleteThis();
        }
    }
    Page* value401 = self->pHead;
    self->pCurrHeadPos = reinterpret_cast<char*>(reinterpret_cast<uint64_t>(self->pCurrHeadPos) + 8);
    const uint64_t value521 = reinterpret_cast<uint64_t>(self->pCurrHeadPos);
    if (value521 < (reinterpret_cast<uint64_t>(value401) - 0xffffffffffffff80ULL)) {
        self->Size = (self->Size - 1);
        return (reinterpret_cast<uint64_t>(value401) - 0xffffffffffffff80ULL);
    } else {
        const uint64_t callResult651 = BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        self->Size = (self->Size - 1);
        return callResult651;
    }
}
}   // namespace ns_BSTObjectArena_ClearFront_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16

// @f4 0x1402be950  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_NiPointer {
struct Chunk
{
    void* Entries[6];
    Chunk* nextFree;
};

struct BSTBTreePolicy
{
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Chunk* pRoot;
    Chunk* pAvailNodes;
};

void BSTBTreePolicy_ClearNode_NiPointer(BSTBTreePolicy* pool, Chunk** root, uint32_t* traversalState, bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* pool, Chunk* chunk);

void BSTBTreePolicy_ClearImpl_NiPointer(BSTBTreePolicy* pool, bool abFreeMemory)
{
    uint32_t traversalState;
    BSTBTreePolicy_ClearNode_NiPointer(pool, &pool->pRoot, &traversalState, abFreeMemory);
    if (abFreeMemory)
    {
        Chunk* chunk = pool->pAvailNodes;
        while (chunk)
        {
            Chunk* released = chunk;
            chunk = chunk->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(pool, released);
        }
    }
    pool->uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_NiPointer

// @f4 0x1402be9b0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSDismember {
extern void BSTBTreePolicy_ClearNode_BSDismember(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSDismember(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSDismember(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSDismember

// @f4 0x1402bea50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_FinalizeDismembermentData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_FinalizeDismembermentData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_FinalizeDismembermentData

// @f4 0x1402beaa0  bscore/bstalignedheaparrayallocator.h:95
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate {
class PinnedArrayAllocator;
void BSTAlignedHeapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class BSTAlignedHeapArrayAllocator_16_AllocatorFunctor
{
public:
    void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* pAllocator;
};

void BSTAlignedHeapArrayAllocator_16_AllocatorFunctor::BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedHeapArrayAllocatorBase_Deallocate(pAllocator);
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate

// @f4 0x1402beab0  game/ai/combat/VATS.h:59
namespace ns_VATSCommand_DecRef {
extern void HitData_ClearVATSCommand(void *state);
// src: reasoned release of a self-owned reference and its atomic count.
long ReleaseSelfOwnedReference(void *state) {
  uint8_t *data = static_cast<uint8_t *>(state);
  if (*reinterpret_cast<const uint32_t *>(data) == 2 &&
      *reinterpret_cast<void *const *>(data + 0x98) == state)
    HitData_ClearVATSCommand(data + 0x20);
  return _InterlockedDecrement(reinterpret_cast<long *>(data));
}
}   // namespace ns_VATSCommand_DecRef

// @f4 0x1402beaf0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_NiPointer {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x30];
    BSTBTreePolicy_Node* unknown030;
    uint8_t unknown038[0x30];
    int32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint8_t unknown000[0xc];
    int32_t uiAllocatedSize;
    uint8_t unknown010[0x8];
    BSTBTreePolicy_Node* pAvailNodes;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy*, BSTBTreePolicy_Node*, bool);

void BSTBTreePolicy_DeleteNode_NiPointer(BSTBTreePolicy* object, BSTBTreePolicy_Node* apNode, bool abFreeMemory)
{
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, apNode, abFreeMemory);
        object->uiAllocatedSize -= 6;
        return;
    }
    BSTBTreePolicy_Node* previous = object->pAvailNodes;
    apNode->uiUsedEntries = 0;
    apNode->unknown030 = previous;
    object->pAvailNodes = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_NiPointer

// @f4 0x1402beb30  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSDismember {
struct Node { char pad00[0x30]; Node* pNodes[7]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSDismember(layout::BSTBTreePolicy_BSFixedString_unsigned_int* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_BSFixedString_unsigned_int* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        obj->uiAllocatedSize -= 6;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSDismember

// @f4 0x1402beba0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSDismember {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct BSDismember_SeveredLimbData
{
    NiRefObject* spLimb;
    uint8_t refCount[0xb8];
};

struct BSTArray
{
    BSDismember_SeveredLimbData* pBuffer;
};

void BSTArray_DestructItems_BSDismember(BSTArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSDismember_SeveredLimbData* ploc = &array->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        NiRefObject* object = ploc->spLimb;
        if (object && _InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
            object->DeleteThis();
        ++ploc;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSDismember

// @f4 0x1402bebf0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSSubIndexTriShape {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_BSSubIndexTriShape(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSSubIndexTriShape

// @f4 0x1402bee90  shared/tempeffects/BSDismember.cpp:397
namespace ns_BSDismember_FindRootFunctor_DoFind {
class NiNode;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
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
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};


namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class NiNode : public NiAVObject
{
public:
    template<class F> BSContainer::ForEachResult ForEachChild(const F& visit) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
            if (child)
                result = visit(child);
        }
        return result;
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};


template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTreePolicy : public Alloc
{
    struct Node;
    struct NoOpFunctor {};
    unsigned int size;  // inferred entry count
    unsigned int capacity;  // inferred allocated entry capacity
    Node* pRoot;
    template<class F> static bool Search(const Node*, const K&, F&);
public:
    bool Contains(const K& key) const
    {
        NoOpFunctor f;
        if (pRoot)
            return Search(pRoot, key, f);
        return false;
    }
};

template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTree : public BSTBTreePolicy<K,V,Entry,Alloc,MaxSize,Flags> {};

namespace BSDismember
{
    struct BoneMapEntry;
    class FindRootFunctor
    {
        BSTBTree<BSFixedString,unsigned int,BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>& rMap;
        NiNode* pRoot;
        unsigned int RootCount;
        bool DoFind(NiNode* apNode);
    };
}

// src: PC_PDB_2019 0x1402bee90
bool BSDismember::FindRootFunctor::DoFind(NiNode* apNode)
{
    unsigned int count = 0;
    apNode->ForEachChild([&](NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && DoFind(node))
            ++count;
        return BSContainer::Continue;
    });

    bool bmapped = rMap.Contains(apNode->m_kName);
    if (bmapped || count > 1 || (count == 1 && RootCount == 0))
    {
        pRoot = apNode;
        RootCount = count;
    }
    return bmapped;
}
}   // namespace ns_BSDismember_FindRootFunctor_DoFind

// @f4 0x1402bf000  shared/tempeffects/BSDismember.cpp:385
uint64_t BSDismember_FindRootFunctor_DoFind();

uint64_t BSDismember_FindRootFunctor_Find(uint64_t self, uint64_t apNode)
{
    if (!(apNode == 0)) {
        BSDismember_FindRootFunctor_DoFind();
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        return value2;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    return value1;
}

// @f4 0x1402bf060  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSDismember_2 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSDismember_2(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSDismember_2(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSDismember_2

// @f4 0x1402bf0c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_FinalizeDismembermentData {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct BSTScatterTableEntry
{
    uint32_t Key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t Value;     // 0x08
    BSTScatterTableEntry* pNext;  // 0x10
};

struct BSTScatterTableBase
{
    uint32_t unk00;        // 0x00
    uint32_t uiSize;         // 0x04
    uint64_t m_next;        // 0x08
    BSTScatterTableEntry* pTerminator;      // 0x10
    uint64_t unk18;        // 0x18
    BSTScatterTableEntry* pTable;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_FinalizeDismembermentData(BSTScatterTableBase* table, const layout::BSPointerHandle_TESObjectREFR* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->iBits, 0);

    BSTScatterTableEntry* found = nullptr;
    if (table->pTable != nullptr)
    {
        BSTScatterTableEntry* bucket = &table->pTable[hash & (table->uiSize - 1)];
        if (bucket != nullptr && bucket->pNext != nullptr)
        {
            do
            {
                if (bucket->Key == aKey->iBits)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->pNext;
            } while (bucket != nullptr && bucket != table->pTerminator);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->Value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_FinalizeDismembermentData

// @f4 0x1402bf190  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values FinalizeDismembermentData*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData

// @f4 0x1402bf200  shared/tempeffects/BSDismember.h:486
namespace ns_BSDismembermentExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDismembermentExtraData_ms_RTTI;

class BSDismembermentExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentExtraData::GetRTTI() const
{
    return &BSDismembermentExtraData_ms_RTTI;
}
}   // namespace ns_BSDismembermentExtraData_GetRTTI

// @f4 0x1402bf210  shared/tempeffects/BSDismember.h:451
namespace ns_BSDismembermentLimbExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDismembermentLimbExtraData_ms_RTTI;

class BSDismembermentLimbExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentLimbExtraData::GetRTTI() const
{
    return &BSDismembermentLimbExtraData_ms_RTTI;
}
}   // namespace ns_BSDismembermentLimbExtraData_GetRTTI

// @f4 0x1402bf220  bsshader/BSShaderMaterial.h:116
namespace ns_BSShaderMaterialExtraData_GetRTTI {
class NiRTTI;
extern const NiRTTI BSShaderMaterialExtraData_ms_RTTI;

class BSShaderMaterialExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

const NiRTTI* BSShaderMaterialExtraData::GetRTTI() const
{
    return &BSShaderMaterialExtraData_ms_RTTI;
}
}   // namespace ns_BSShaderMaterialExtraData_GetRTTI

// @f4 0x1402bf230  gamebryo/corelibs/nimain/NiMatrix3.inl:154
namespace ns_NiMatrix3_GetRow_BSDismember {
// Reasoned: three parallel arrays of four; reads all three values at an index.
struct NiMatrix3
{
    void NiMatrix3_GetRow_BSDismember(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const;

    uint32_t first[4];  // 0x00
    uint32_t second[4]; // 0x10
    uint32_t third[4];  // 0x20
};

void NiMatrix3::NiMatrix3_GetRow_BSDismember(uint32_t uiRow, uint32_t* f0, uint32_t* f1, uint32_t* f2) const
{
    *f0 = first[uiRow];
    *f1 = second[uiRow];
    *f2 = third[uiRow];
}
}   // namespace ns_NiMatrix3_GetRow_BSDismember

// @f4 0x1402bf250  gamebryo/corelibs/nimain/NiMatrix3.inl:143
namespace ns_NiMatrix3_GetRow_NiPoint3 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float m_pEntry[3][4];
    void GetRow(uint32_t column, NiPoint3* out) const;
};

// Copies one column of the matrix into the point.
void NiMatrix3::GetRow(uint32_t uiRow, NiPoint3* row) const
{
    row->x = m_pEntry[0][uiRow];
    row->y = m_pEntry[1][uiRow];
    row->z = m_pEntry[2][uiRow];
}
}   // namespace ns_NiMatrix3_GetRow_NiPoint3

// @f4 0x1402bf270  shared/tesforms/gameplay/BGSCameraShot.h:158
// Stand-in for the pointed-to type until include/ defines it.
struct BGSCameraShot {
    uint8_t unknown0[104];
    int Data_eTarget;
    int GetTargetObject();
};

// Reads the value through argument 1.
int BGSCameraShot::GetTargetObject() { return Data_eTarget; }

// @f4 0x1402bf280  shared/tempeffects/BSDismember.h:474
namespace ns_BSDismembermentLimbExtraData_GetValue {
// Stand-in for the pointed-to type until include/ defines it.
struct BSDismembermentLimbExtraData {
    uint8_t unknown0[24];
    int iValue;
    int GetValue();
};

// Reads the value through argument 1.
int BSDismembermentLimbExtraData::GetValue() { return iValue; }
}   // namespace ns_BSDismembermentLimbExtraData_GetValue

// @f4 0x1402bf290  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSDismember(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x1402bf2b0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember_2 {
// Forward declarations for types not in shared headers
struct FinalizeDismembermentData; // src: PDB 1.10.155

struct BSUntypedPointerHandle_21_5 // src: PDB 1.10.155
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR // src: PDB 1.10.155
    : BSUntypedPointerHandle_21_5
{
};

struct BSTScatterTableDefaultKVStorage_REFR_FinalizeDism // src: PDB 1.10.155
{
    BSPointerHandle_TESObjectREFR Key;
    FinalizeDismembermentData* Value;
};

struct __declspec(align(8)) BSTScatterTableEntry_REFR_FinalizeDism // src: PDB 1.10.155
    : BSTScatterTableDefaultKVStorage_REFR_FinalizeDism
{
    BSTScatterTableEntry_REFR_FinalizeDism* pNext;
};

struct BSTScatterTableKernel // src: PDB 1.10.155
{
    char pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_REFR_FinalizeDism* pTerminator;

    const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_HashToEntry_BSDismember_2(
        const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
        unsigned int auiHashValue);
};

// HashToEntry: compute the bucket slot for the given hash value // src: PDB 1.10.155
const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel::BSTScatterTableKernel_HashToEntry_BSDismember_2(
    const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
    unsigned int auiHashValue)
{
    return &apTable[auiHashValue & (this->uiSize - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember_2

// @f4 0x1402bf2d0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_FinalizeDismembermentData(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x1402bf2e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSDismember {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, aiReserveSize, 0xc0);
}
}   // namespace ns_BSTArray_InitialReserve_BSDismember

// @f4 0x1402bf340  gamebryo/corelibs/nimain/NiMatrix3.inl:316
namespace ns_NiMatrix3_Inverse_BSDismember {
uint64_t NiMatrix3_Inverse_Workshop();

uint64_t NiMatrix3_Inverse_BSDismember(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiMatrix3_Inverse_Workshop();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return arg2;
    }
    _mm_store_ps(reinterpret_cast<float*>(arg2), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x10), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x20), _mm_setzero_ps());
    return arg2;
}
}   // namespace ns_NiMatrix3_Inverse_BSDismember

// @f4 0x1402bf370  gamebryo/corelibs/nimain/NiTransform.h:272
namespace ns_NiTransform_InvertNonUniform {
struct NiMatrix3
{
    float m_pEntry[3][4];
};

struct __declspec(align(16)) AlignedVector3
{
    float x;
    float y;
    float z;
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    Vector3 m_Translate;
    float m_fScale;
    void InvertNonUniform(NiTransform& inverse) const;
};

void NiMatrix3_Inverse_Workshop(const NiMatrix3* input, NiMatrix3* inverse);

void NiTransform::InvertNonUniform(NiTransform& arDest) const
{
    NiMatrix3_Inverse_Workshop(&m_Rotate, &arDest.m_Rotate);
    const float inverseScale = 1.0f / m_fScale;
    arDest.m_fScale = inverseScale;

    const float x = -m_Translate.x;
    const float y = -m_Translate.y;
    const float z = -m_Translate.z;
    const NiMatrix3& matrix = arDest.m_Rotate;

    AlignedVector3 rotated;
    rotated.x = y * matrix.m_pEntry[1][0] + x * matrix.m_pEntry[0][0] + z * matrix.m_pEntry[2][0];
    rotated.y = y * matrix.m_pEntry[1][1] + x * matrix.m_pEntry[0][1] + z * matrix.m_pEntry[2][1];
    rotated.z = y * matrix.m_pEntry[1][2] + x * matrix.m_pEntry[0][2] + z * matrix.m_pEntry[2][2];

    // Only the three coordinate lanes are stored. The fourth lane is padding.
    const __m128 translated = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_load1_ps(&inverseScale));
    arDest.m_Translate.x = translated.m128_f32[0];
    arDest.m_Translate.y = translated.m128_f32[1];
    arDest.m_Translate.z = translated.m128_f32[2];
}
}   // namespace ns_NiTransform_InvertNonUniform

// @f4 0x1402bf470  gamebryo/corelibs/nimain/NiMatrix3.inl:510
namespace ns_NiMatrix3_MakeYRotation {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR1;
extern "C" const __m128 DirectX_g_XMNegateZ;

struct XMMATRIX3_ { __m128 m_pEntry[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationY_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX_ M;
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}


class NiMatrix3 {
public:
    void MakeYRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1402bf470
void NiMatrix3::MakeYRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationY_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace ns_NiMatrix3_MakeYRotation

// @f4 0x1402bf4e0  bscore/bstbtree.h:952
// BSTBTreePolicy_MoveToNode_NiPointer: copies count items from one block to another, from and to the given indices, in both of the block's
// parallel arrays of seven 8-byte items. The block is a private stand-in; the item type is known only by its width.

struct ItemBlock
{
    uint64_t first[7];
    uint64_t second[7];
};

void BSTBTreePolicy_MoveToNode_NiPointer(ItemBlock* target, uint32_t targetIndex, const ItemBlock* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        size_t size = count * sizeof(uint64_t);
        memcpy_s(&target->first[targetIndex], size, &source->first[sourceIndex], size);
        memcpy_s(&target->second[targetIndex], size, &source->second[sourceIndex], size);
    }
}

// @f4 0x1402bf560  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSDismember(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x1402bf5e0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_NiPointer {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_NiPointer(void* pool)
{
    uint8_t* presult = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (presult != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(presult + 0x30);
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_NiPointer

// @f4 0x1402bf630  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSDismember {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSDismember(layout::BSTBTreePolicy_BSFixedString_unsigned_int* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSDismember

// @f4 0x1402bf680  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDismembermentManager {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[256];
    volatile long uiQueueStart;
    char pad804[0x7c];
    volatile long uiQueueFetched;
    char pad884[0x7c];
    volatile long uiQueueEnd;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(BSTLocklessQueue_PtrMultiProdCons* ring)
{
    unsigned int i = ring->uiQueueStart;
    for (;;) {
        if (i == ring->uiQueueEnd)
            return 0;
        if (_InterlockedCompareExchange(&ring->uiQueueStart, i + 1, i) == i)
            break;
        i = ring->uiQueueStart;
    }
    void* pelement = ring->QueueA[i & 0xff];
    ring->QueueA[i & 0xff] = 0;
    unsigned int j = ring->uiQueueFetched;
    while (!ring->QueueA[ring->uiQueueFetched & 0xff]) {
        if (ring->uiQueueFetched == ring->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&ring->uiQueueFetched, j + 1, j) != j)
            break;
        j = ring->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDismembermentManager

// @f4 0x1402bf730  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_FinalizeDismembermentData()
{
}

// @f4 0x1402bf740  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_NiAVObject(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}

// @f4 0x1402bf750  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x380); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd

// @f4 0x1402bf760  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x700); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1402bf770  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd

// @f4 0x1402bf780  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BGSBodyPartDefs {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BGSBodyPartDefs(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_PageEnd_BGSBodyPartDefs

// @f4 0x1402bf790  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_NiAVObject(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}

// @f4 0x1402bf7a0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x380); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT

// @f4 0x1402bf7b0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x700); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1402bf7c0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT

// @f4 0x1402bf7d0  bscore/bstalignedheaparrayallocator.h:57
namespace ns_BSTAlignedHeapArrayAllocatorBase_QAllocSize {
// Stand-in for the pointed-to type until include/ defines it.
struct BSTAlignedHeapArrayAllocatorBase {
    uint8_t unknown0[8];
    int iAllocSize;
    int QAllocSize();
};

// Reads the value through argument 1.
int BSTAlignedHeapArrayAllocatorBase::QAllocSize() { return iAllocSize; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QAllocSize

// @f4 0x1402bf7e0  gamebryo/corelibs/nimain/BSSkinInstance.h:146
namespace ns_BSSkin_Instance_QBones {
struct Instance {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QBones();
};

void* Instance::QBones() {
    return &unk10;
}
}   // namespace ns_BSSkin_Instance_QBones

// @f4 0x1402bf7f0  bscore/bstalignedheaparrayallocator.h:40
namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismember {
// Stand-in for the pointed-to type until include/ defines it.
struct BSTAlignedHeapArrayAllocatorBase {
    uint64_t pBuffer;
    uint64_t QBuffer();
};

// Reads the value through argument 1.
uint64_t BSTAlignedHeapArrayAllocatorBase::QBuffer() { return pBuffer; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismember

// @f4 0x1402bf800  shared/tempeffects/BSDismember.h:669
namespace ns_BGSDismembermentManager_DismemberStateRing_QCommitted {
struct DismemberStateRing {
    char m_pad_0x0[0x8240];
    void* Committed;
    void* QCommitted();
};

void* DismemberStateRing::QCommitted() { return Committed; }
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_QCommitted

// @f4 0x1402bf810  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_FinalizeDismembermentData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData(void*);

void BSTHashMapBase_QContainsKey_FinalizeDismembermentData(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_FinalizeDismembermentData

// @f4 0x1402bf820  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSDismember {

namespace BSDismember {
struct BoneMapEntry;
}

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->uiUsedEntries;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->Entries[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->Entries[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->pNodes[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoneMapPolicy;
typedef BSTHashMapTraits<BSFixedString, unsigned int, BoneMapPolicy> BoneMapTraits;

// src: PC_PDB_2019 0x1402bf820
template <>
bool BSTHashMapBase<BoneMapTraits>::QContainsKey(const BSFixedString& aKey) const {
    return QContainsKeyImpl(aKey);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSDismember

// @f4 0x1402bf840  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_FinalizeDismembermentData {
struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int pad0C;
    BSTScatterTableEntry* pTerminator;
};

bool BSTScatterTableKernel_QContainsKey_FinalizeDismembermentData(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, unsigned int auiHashValue, const layout::BSPointerHandle_TESObjectREFR* aKey)
{
    BSTScatterTableEntry* found = 0;
    BSTScatterTableEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry && entry->pNext != 0) {
            do {
                if (entry->Key == aKey->iBits) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_FinalizeDismembermentData

// @f4 0x1402bf8c0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData {
struct BSTScatterTableEntry
{
    uint32_t Key;                     // 0x00
    char pad04[0xc];
    BSTScatterTableEntry* pNext;        // 0x10: null when the slot is empty
};

struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;                // 0x04: power of two
    char pad08[0x8];
    BSTScatterTableEntry* pTerminator;    // 0x10: end of a chain
    char pad18[0x8];
    BSTScatterTableEntry* pTable;     // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline BSTScatterTableEntry* Find(BSTScatterTableBase* table, BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    BSTScatterTableEntry* result = 0;
    if (entries)
    {
        BSTScatterTableEntry* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData(BSTScatterTableBase* table, const layout::BSPointerHandle_TESObjectREFR* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->iBits, 0);
    BSTScatterTableEntry* entry = Find(table, table->pTable, hash, reinterpret_cast<const uint32_t*>(aKey));
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData

// @f4 0x1402bfb90  bscore/bstalignedheaparrayallocator.h:92
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate {
struct BSTAlignedHeapArrayAllocator_16_AllocatorFunctor {
    uint8_t unknown000[8];
    void* pAllocator;
};

void BSTAlignedHeapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate(BSTAlignedHeapArrayAllocator_16_AllocatorFunctor* object, uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTAlignedHeapArrayAllocatorBase_Reallocate(object->pAllocator, 0x10, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize);
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate

// @f4 0x1402bfbc0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_FinalizeDismembermentData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSDismember_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_FinalizeDismembermentData(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSDismember_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_FinalizeDismembermentData
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402bfcd0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_VATSCommand_Release {
// Drops a reference to a counted object (count at +0): when only it and its own self-reference (+0x98 == this)
// remain, the self-reference is broken first (HitData_ClearVATSCommand on +0x20); the last release destroys it
// (VATSCommand_dtor) and frees it to the MemoryManager. Real names unknown.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct HitData
{
    void HitData_ClearVATSCommand() throw();
};

struct VATSCommand
{
    ~VATSCommand() { VATSCommand_dtor(); }
    void VATSCommand_dtor() throw();

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }

    long uiRefCount;                 // 00
    char unk04[0x20 - 0x04];
    HitData hitData;    // 20
    char unk21[0x98 - 0x21];
    VATSCommand* hitData_spVATSCommand;        // 98
};

void Release(VATSCommand* apPtr)
{
    if (apPtr) {
        if (apPtr->uiRefCount == 2 && apPtr->hitData_spVATSCommand == apPtr)
            apPtr->hitData.HitData_ClearVATSCommand();
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_VATSCommand_Release

// @f4 0x1402bfd60  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_FinalizeDismembermentData {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(void* table, void* buckets, uint32_t hash, const uint32_t* key, uint64_t& value);

// The counted table sits at 0x08 of the owner; its bucket block is at table+0x20.  src: reasoned name
struct InnerTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// The owner of the counted table.  src: reasoned name
struct TableOwner {
    char pad00[8];
    InnerTable table;  // 0x08
};

// Inserts the value under the key's hash.  src: reasoned name
void TableOwner_Insert(TableOwner* self, const uint32_t* aKey, uint64_t value)
{
    InnerTable* table = &self->table;

    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    uint64_t entry = value;
    BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(table, table->buckets, hash, aKey, entry);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_FinalizeDismembermentData

// @f4 0x1402bfdc0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_FinalizeDismembermentData {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_FinalizeDismembermentData(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_FinalizeDismembermentData

// @f4 0x1402bfdf0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_FinalizeDismembermentData {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool BSTScatterTableBase_RemoveAtImpl_FinalizeDismembermentData(void* table, const uint32_t* aKey, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x20);
    void* tmp = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(table, entries, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_FinalizeDismembermentData

// @f4 0x1402bfe50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0x100];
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
void BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16(BSTObjectArena* q, bool abFreeMemory) {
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16

// @f4 0x1402bfed0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_16 {
// Intrusive singly-linked list bookkeeping: takes the head node of the live
// list (link at node+0x380), optionally releases it through the shared heap
// object, otherwise moves it onto the spare list kept in the same header.

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page {
    unsigned __int64 unk000;  // +0x000
    unsigned __int64 unk008;  // +0x008
    unsigned __int64 unk010;  // +0x010
    unsigned __int64 unk018;  // +0x018
    unsigned __int64 unk020;  // +0x020
    unsigned __int64 unk028;  // +0x028
    unsigned __int64 unk030;  // +0x030
    unsigned __int64 unk038;  // +0x038
    unsigned __int64 unk040;  // +0x040
    unsigned __int64 unk048;  // +0x048
    unsigned __int64 unk050;  // +0x050
    unsigned __int64 unk058;  // +0x058
    unsigned __int64 unk060;  // +0x060
    unsigned __int64 unk068;  // +0x068
    unsigned __int64 unk070;  // +0x070
    unsigned __int64 unk078;  // +0x078
    unsigned __int64 unk080;  // +0x080
    unsigned __int64 unk088;  // +0x088
    unsigned __int64 unk090;  // +0x090
    unsigned __int64 unk098;  // +0x098
    unsigned __int64 unk0A0;  // +0x0A0
    unsigned __int64 unk0A8;  // +0x0A8
    unsigned __int64 unk0B0;  // +0x0B0
    unsigned __int64 unk0B8;  // +0x0B8
    unsigned __int64 unk0C0;  // +0x0C0
    unsigned __int64 unk0C8;  // +0x0C8
    unsigned __int64 unk0D0;  // +0x0D0
    unsigned __int64 unk0D8;  // +0x0D8
    unsigned __int64 unk0E0;  // +0x0E0
    unsigned __int64 unk0E8;  // +0x0E8
    unsigned __int64 unk0F0;  // +0x0F0
    unsigned __int64 unk0F8;  // +0x0F8
    unsigned __int64 unk100;  // +0x100
    unsigned __int64 unk108;  // +0x108
    unsigned __int64 unk110;  // +0x110
    unsigned __int64 unk118;  // +0x118
    unsigned __int64 unk120;  // +0x120
    unsigned __int64 unk128;  // +0x128
    unsigned __int64 unk130;  // +0x130
    unsigned __int64 unk138;  // +0x138
    unsigned __int64 unk140;  // +0x140
    unsigned __int64 unk148;  // +0x148
    unsigned __int64 unk150;  // +0x150
    unsigned __int64 unk158;  // +0x158
    unsigned __int64 unk160;  // +0x160
    unsigned __int64 unk168;  // +0x168
    unsigned __int64 unk170;  // +0x170
    unsigned __int64 unk178;  // +0x178
    unsigned __int64 unk180;  // +0x180
    unsigned __int64 unk188;  // +0x188
    unsigned __int64 unk190;  // +0x190
    unsigned __int64 unk198;  // +0x198
    unsigned __int64 unk1A0;  // +0x1A0
    unsigned __int64 unk1A8;  // +0x1A8
    unsigned __int64 unk1B0;  // +0x1B0
    unsigned __int64 unk1B8;  // +0x1B8
    unsigned __int64 unk1C0;  // +0x1C0
    unsigned __int64 unk1C8;  // +0x1C8
    unsigned __int64 unk1D0;  // +0x1D0
    unsigned __int64 unk1D8;  // +0x1D8
    unsigned __int64 unk1E0;  // +0x1E0
    unsigned __int64 unk1E8;  // +0x1E8
    unsigned __int64 unk1F0;  // +0x1F0
    unsigned __int64 unk1F8;  // +0x1F8
    unsigned __int64 unk200;  // +0x200
    unsigned __int64 unk208;  // +0x208
    unsigned __int64 unk210;  // +0x210
    unsigned __int64 unk218;  // +0x218
    unsigned __int64 unk220;  // +0x220
    unsigned __int64 unk228;  // +0x228
    unsigned __int64 unk230;  // +0x230
    unsigned __int64 unk238;  // +0x238
    unsigned __int64 unk240;  // +0x240
    unsigned __int64 unk248;  // +0x248
    unsigned __int64 unk250;  // +0x250
    unsigned __int64 unk258;  // +0x258
    unsigned __int64 unk260;  // +0x260
    unsigned __int64 unk268;  // +0x268
    unsigned __int64 unk270;  // +0x270
    unsigned __int64 unk278;  // +0x278
    unsigned __int64 unk280;  // +0x280
    unsigned __int64 unk288;  // +0x288
    unsigned __int64 unk290;  // +0x290
    unsigned __int64 unk298;  // +0x298
    unsigned __int64 unk2A0;  // +0x2A0
    unsigned __int64 unk2A8;  // +0x2A8
    unsigned __int64 unk2B0;  // +0x2B0
    unsigned __int64 unk2B8;  // +0x2B8
    unsigned __int64 unk2C0;  // +0x2C0
    unsigned __int64 unk2C8;  // +0x2C8
    unsigned __int64 unk2D0;  // +0x2D0
    unsigned __int64 unk2D8;  // +0x2D8
    unsigned __int64 unk2E0;  // +0x2E0
    unsigned __int64 unk2E8;  // +0x2E8
    unsigned __int64 unk2F0;  // +0x2F0
    unsigned __int64 unk2F8;  // +0x2F8
    unsigned __int64 unk300;  // +0x300
    unsigned __int64 unk308;  // +0x308
    unsigned __int64 unk310;  // +0x310
    unsigned __int64 unk318;  // +0x318
    unsigned __int64 unk320;  // +0x320
    unsigned __int64 unk328;  // +0x328
    unsigned __int64 unk330;  // +0x330
    unsigned __int64 unk338;  // +0x338
    unsigned __int64 unk340;  // +0x340
    unsigned __int64 unk348;  // +0x348
    unsigned __int64 unk350;  // +0x350
    unsigned __int64 unk358;  // +0x358
    unsigned __int64 unk360;  // +0x360
    unsigned __int64 unk368;  // +0x368
    unsigned __int64 unk370;  // +0x370
    unsigned __int64 unk378;  // +0x378
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pNext;                // +0x380
};

struct List {
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* head;                // +0x00
    List* self;                // +0x08
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* end;                 // +0x10
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* spare;               // +0x18
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pCurrAddPos;               // +0x20
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pCurrHeadPos;               // +0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(List* list, BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* node);

void BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_16(List* list, bool abFreeMemory)
{
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* node = list->head;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pnext = node->pNext;
    if (node == list->end) {
        list->self = list;
        list->pCurrAddPos = 0;
        list->pCurrHeadPos = 0;
        list->end = 0;
    } else {
        list->pCurrHeadPos = pnext;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(list, node);
        list->head = pnext;
        return;
    }
    node->pNext = list->spare;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* old = list->head;
    list->head = pnext;
    list->spare = old;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_16

// @f4 0x1402bff50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0x80];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};
void BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16* q, bool abFreeMemory) {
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16

// @f4 0x1402bffd0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_NiAVObject {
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

void* BSTObjectArena_Reserve_NiAVObject(BSTObjectArena* pool)
{
    Page* cur_blk = pool->pCurr;
    if (!cur_blk || reinterpret_cast<uint8_t*>(pool->pCurrAddPos) == reinterpret_cast<uint8_t*>(cur_blk) + 0x100) {
        uint8_t* blk = reinterpret_cast<uint8_t*>(pool->pAvail);
        if (blk) {
            pool->pAvail = reinterpret_cast<Page*>(*reinterpret_cast<uint8_t**>(blk + 0x100));
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 0x108);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 0x100) = nullptr;
            *reinterpret_cast<uint8_t**>(pool->ppTail) = blk;
            pool->ppTail = reinterpret_cast<Page**>(blk + 0x100);
        }
        pool->pCurr = reinterpret_cast<Page*>(blk);
        pool->pCurrAddPos = reinterpret_cast<char*>(blk);
        if (!pool->pCurrHeadPos) {
            pool->pCurrHeadPos = reinterpret_cast<char*>(blk);
        }
    }
    void* presult = pool->pCurrAddPos;
    ++(pool->Size);
    pool->pCurrAddPos = reinterpret_cast<char*>(static_cast<uint8_t*>(presult) + 0x10);
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_NiAVObject

// @f4 0x1402c0060  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page {
    char cBuffer[0x380];
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pNext;
};
struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16 {
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pHead;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page** ppTail;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pCurr;
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16* q) {
    BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x380) {
        BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x388);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x38;
    return presult;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve

// @f4 0x1402c00f0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve {
struct ItemPoolBlock
{
    void* items[16];
    ItemPoolBlock* next;
};

struct ItemPoolHeap
{
    void* heap;
};

struct BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16
{
    ItemPoolHeap pHead;
    ItemPoolBlock** ppTail;
    ItemPoolBlock* pCurr;
    ItemPoolBlock* pAvail;
    void** pCurrAddPos;
    ItemPoolBlock* pCurrHeadPos;
    uint32_t Size;
};

void* BSTObjectArenaHeapAlloc_Allocate(ItemPoolHeap* allocator, size_t size);

// src: reasoned name (hands out the next slot, chaining a new block when the current one is full)
void** BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16* pool)
{
    if (!pool->pCurr || pool->pCurrAddPos == pool->pCurr->items + 16) {
        ItemPoolBlock* block = pool->pAvail;
        if (block)
            pool->pAvail = block->next;
        else
            block = static_cast<ItemPoolBlock*>(BSTObjectArenaHeapAlloc_Allocate(&pool->pHead, sizeof(ItemPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->ppTail = block;
            pool->ppTail = &block->next;
        }
        pool->pCurr = block;
        pool->pCurrAddPos = block->items;
        if (!pool->pCurrHeadPos)
            pool->pCurrHeadPos = block;
    }
    ++pool->Size;
    return pool->pCurrAddPos++;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve

// @f4 0x1402c0180  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BGSBodyPartDefs {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t align);

struct BSTObjectArena
{
    void* pScrapHeap;
    uint64_t pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    uint32_t Size;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve_BGSBodyPartDefs(BSTObjectArena* self)
{
    void* node = self->pCurr;
    if (node == nullptr || self->pCurrAddPos == (uint8_t*)node + 0x80)
    {
        void* next = self->pAvail;
        if (next != nullptr)
        {
            self->pAvail = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate(self->pScrapHeap, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->ppTail) = node;
            self->ppTail = link;
        }

        self->pCurr = node;
        self->pCurrAddPos = node;
        if (self->pCurrHeadPos == nullptr)
        {
            self->pCurrHeadPos = node;
        }
    }
    void* presult = self->pCurrAddPos;
    ++self->Size;
    self->pCurrAddPos = (uint8_t*)presult + 4;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSBodyPartDefs

// @f4 0x1402c0270  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSDismember_2 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSDismember_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDismember_2

// @f4 0x1402c03d0  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember {
struct Allocator;
struct InternedString;
struct EntryValue;

struct BSTBTreePolicy_Node
{
    InternedString* Entries[6];
    BSTBTreePolicy_Node* next;
    EntryValue* values[6];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    Allocator* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* table, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(BSTBTreePolicy* table, BSTBTreePolicy_Node** root, const InternedString* key,
                   const EntryValue* value, uint32_t* insertionIndex, bool insert);

inline BSTBTreePolicy_Node* AcquireBlock(BSTBTreePolicy* table)
{
    BSTBTreePolicy_Node* block = table->pAvailNodes;
    if (block)
        table->pAvailNodes = block->next;
    else
    {
        block = BSTObjectArenaScrapAlloc_Allocate(table, 128);
        table->uiAllocatedSize += 6;
    }
    block->uiUsedEntries = 0;
    return block;
}

bool BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember(BSTBTreePolicy* table, const InternedString* arKey, const EntryValue* arValue)
{
    if (!table->pRoot)
    {
        BSTBTreePolicy_Node* root = AcquireBlock(table);
        table->pRoot = root;
        root->next = 0;
    }

    uint32_t insertionIndex;
    return BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(table, &table->pRoot, arKey, arValue, &insertionIndex, true);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember

// @f4 0x1402c0460  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet {
// BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (BSTObjectArenaScrapAlloc_Allocate, 0x80 bytes, counting 6 more units), emptied and made the root;
// then BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BSTBTreePolicy
{
    void BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet(void* key, void* value);
    MapBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);   // allocates a block
    void BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t uiAllocatedSize;
    MapBlock* pRoot;
    MapBlock* pAvailNodes;
};

void BSTBTreePolicy::BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet(void* arKey, void* arValue)
{
    if (!pRoot)
    {
        MapBlock* block = pAvailNodes;
        if (block)
        {
            pAvailNodes = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(MapBlock));
            uiAllocatedSize += 6;
        }
        block->count = 0;
        pRoot = block;
        block->next = 0;
    }
    InsertResult* functor;
    BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(&pRoot, arKey, arValue, &functor, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet

// @f4 0x1402c04f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember_2 {
// A hash map whose entry table sits at +0x20.
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSDismember(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_FinalizeDismembermentData(BSTScatterTableBase* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSDismember_2(BSTScatterTableBase* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSDismember(map, map->pTable, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_FinalizeDismembermentData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember_2

// @f4 0x1402c05b0  bscore/bstbtree.h:188
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSDismember {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

extern "C" void BSTBTreePolicy_Node_SetFromAccum_BSDismember(uint8_t* self, uint32_t auiIndex, uint8_t* arAccum)
{
    uint8_t* slot = self + (static_cast<uint64_t>(auiIndex) * 8);
    if (slot != nullptr) {
        BSFixedString_ctor_2(slot, arAccum);
    }
    uint64_t value = *reinterpret_cast<uint64_t*>(arAccum + 8);
    uint32_t next = auiIndex + 1;
    *reinterpret_cast<uint64_t*>(self + static_cast<uint64_t>(next) * 8 + 0x30) = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSDismember

// @f4 0x1402c0730  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_NiPointer {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void BSTBTreePolicy_ShiftRight_NiPointer(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t remaining = auiEnd - auiStart;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(apNode + auiStart + 1, size, apNode + auiStart, size);
    memmove_s(apNode + auiStart + 8, size, apNode + auiStart + 7, size);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_NiPointer

// @f4 0x1402c07a0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSDismember {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void BSTBTreePolicy_ShiftRight_BSDismember(EntrySlots* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    const uint32_t count = auiEnd - auiStart;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(apNode->entries[0]);
        Entry** entries = apNode->entries + auiStart;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = auiStart;
        memmove_s(&apNode->metadata[firstSlot + 1], bytes, &apNode->metadata[firstSlot], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSDismember

// @f4 0x1402c0830  shared/tempeffects/BSDismember.h:468
namespace ns_BSDismembermentLimbExtraData_Tag {
// src: reasoned name

extern unsigned char BSDismembermentLimbExtraData_sTag[];

void* BSDismembermentLimbExtraData_Tag()
{
    return BSDismembermentLimbExtraData_sTag;
}
}   // namespace ns_BSDismembermentLimbExtraData_Tag

// @f4 0x1402c0840  bsshader/BSShaderDismembermentData.h:71
// src: reasoned name

extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* BSDismember_BSShaderDismembermentExtraData_Tag()
{
    return BSDismember_BSShaderDismembermentExtraData_sTag;
}

// @f4 0x1402c0850  bsshader/BSShaderMaterial.h:131
namespace ns_BSShaderMaterialExtraData_Tag {
// src: reasoned name

extern unsigned char BSShaderMaterialExtraData_TagS[];

void* BSShaderMaterialExtraData_Tag()
{
    return BSShaderMaterialExtraData_TagS;
}
}   // namespace ns_BSShaderMaterialExtraData_Tag

// @f4 0x1402c09b0  bscore/BSTObjectArena.h:555
// src: PDB 1.10.155 name BSTObjectArena::begin; description (ours): constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_begin(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x1429bfad0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember

// @f4 0x1429bfb00  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismember(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429bfb10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember

// @f4 0x1429bfb20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember

// @f4 0x1429bfb30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember

// @f4 0x1429bfb40  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember);
}

// @f4 0x1429bfb50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember

// @f4 0x1429bfb60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember

// @f4 0x1429bfb70  shared/tempeffects/BSDismember.cpp:94
namespace ns_init_BGSDismembermentManager_bDisplayCutPlanes {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDismembermentManager_bDisplayCutPlanes;   // INISetting "bDisplayCutPlanes:Dismemberment"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDismembermentManager_bDisplayCutPlanes();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCutPlanes:Dismemberment": registers it with the INISettingCollection.
// src: STRING "bDisplayCutPlanes:Dismemberment" (the key of the setting at BGSDismembermentManager_bDisplayCutPlanes)
void InitINISetting_bDisplayCutPlanes_Dismemberment()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDismembermentManager_bDisplayCutPlanes);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDismembermentManager_bDisplayCutPlanes);
}
}   // namespace ns_init_BGSDismembermentManager_bDisplayCutPlanes

// @f4 0x1429bfbd0  shared/tempeffects/BSDismember.cpp:93
namespace ns_init_BGSDismembermentManager_iNumSteps {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDismembermentManager_iNumSteps;   // INISetting "iNumSteps:Dismemberment"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDismembermentManager_iNumSteps();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iNumSteps:Dismemberment": registers it with the INISettingCollection.
// src: STRING "iNumSteps:Dismemberment" (the key of the setting at BGSDismembermentManager_iNumSteps)
void InitINISetting_iNumSteps_Dismemberment()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDismembermentManager_iNumSteps);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDismembermentManager_iNumSteps);
}
}   // namespace ns_init_BGSDismembermentManager_iNumSteps

// @f4 0x1429bfc30  shared/tempeffects/BSDismember.cpp:674
namespace ns_init_BSDismembermentExtraData_ms_RTTI {
void NiRTTI_ctor(void* typeInfo, const char* typeName, void* typeData);
extern uint8_t BSDismembermentExtraData_ms_RTTI;
extern uint8_t NiIntegerExtraData_ms_RTTI;

// Registers the BSDismembermentExtraData type.
// src: string "BSDismembermentExtraData" in the executable
void init_BSDismembermentExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSDismembermentExtraData_ms_RTTI, "BSDismembermentExtraData", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace ns_init_BSDismembermentExtraData_ms_RTTI

// @f4 0x1429bfc50  shared/tempeffects/BSDismember.cpp:692
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSDismembermentLimbExtraData_ms_RTTI;
extern uint8_t NiIntegerExtraData_ms_RTTI;
}

// src: string BSDismembermentLimbExtraData; registers this Gamebryo type.
void RegisterType_BSDismembermentLimbExtraData()
{
    NiRTTI_ctor(&BSDismembermentLimbExtraData_ms_RTTI, "BSDismembermentLimbExtraData", &NiIntegerExtraData_ms_RTTI);
}

// @f4 0x1429bfc70  shared/tempeffects/BSDismember.cpp:675
namespace ns_init_BSDismembermentExtraData_sTag {
extern unsigned char BSDismembermentExtraData_sTag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSDismembermentExtraData_sTag();

void init_BSDismembermentExtraData_sTag()
{
    BSFixedString_ctor_char(BSDismembermentExtraData_sTag, "BDY");
    atexit_atonexit(atexit_BSDismembermentExtraData_sTag);
}
}   // namespace ns_init_BSDismembermentExtraData_sTag

// @f4 0x1429bfca0  shared/tempeffects/BSDismember.cpp:693
extern unsigned char BSDismembermentLimbExtraData_sTag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSDismembermentLimbExtraData_sTag();

void init_BSDismembermentLimbExtraData_sTag()
{
    BSFixedString_ctor_char(BSDismembermentLimbExtraData_sTag, "LMB");
    atexit_atonexit(atexit_BSDismembermentLimbExtraData_sTag);
}

// @f4 0x1429bfcd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSDismember {
extern float DEG_1_BSDismember;
extern float DEG_15_BSDismember;

void init_DEG_15_BSDismember()
{
	DEG_15_BSDismember = 15.0f * DEG_1_BSDismember;
}
}   // namespace ns_init_DEG_15_BSDismember

// @f4 0x1429bfcf0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSDismember {
extern float DEG_TO_RAD_BSDismember;
extern float DEG_1_BSDismember;

void init_DEG_1_BSDismember()
{
    DEG_1_BSDismember = DEG_TO_RAD_BSDismember;
}
}   // namespace ns_init_DEG_1_BSDismember

// @f4 0x1429bfd10  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSDismember {
extern float DEG_1_BSDismember;
extern float DEG_90_BSDismember;

void init_DEG_90_BSDismember()
{
	DEG_90_BSDismember = 90.0f * DEG_1_BSDismember;
}
}   // namespace ns_init_DEG_90_BSDismember

// @f4 0x1429bfd30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSDismember[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDismember()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSDismember, 0);
}

// @f4 0x1429bfd40  shared/tempeffects/BSDismember.cpp:187
namespace ns_init_BSDismember_bDebugDismemberments {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSDismember_bDebugDismemberments;   // INISetting "bDebugDismemberments:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSDismember_bDebugDismemberments();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugDismemberments:General": registers it with the INISettingCollection.
// src: STRING "bDebugDismemberments:General" (the key of the setting at BSDismember_bDebugDismemberments)
void InitINISetting_bDebugDismemberments_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSDismember_bDebugDismemberments);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSDismember_bDebugDismemberments);
}
}   // namespace ns_init_BSDismember_bDebugDismemberments

// @f4 0x1429bfda0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismember {
extern float fHk2BSScaleSC_BSDismember;
extern float fBS2HkScaleSC_BSDismember;

float init_bhkConvert_fBS2HkScaleSC_BSDismember()
{
    fBS2HkScaleSC_BSDismember = 1.0f / fHk2BSScaleSC_BSDismember;
    return 1.0f / fHk2BSScaleSC_BSDismember;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismember

// @f4 0x1429bfdc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember {
extern float DEG_15_BSDismember;
extern float fMaxAngleToConsiderForwardC_BSDismember;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember()
{
    fMaxAngleToConsiderForwardC_BSDismember = DEG_15_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember

// @f4 0x1429bfde0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BSDismember;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember = DEG_15_BSDismember;
}

// @f4 0x1429bfe00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSDismember {
extern float DEG_1_BSDismember;
extern float fSmallAngleS_BSDismember;

void init_Movement_Constants_fSmallAngleS_BSDismember()
{
    fSmallAngleS_BSDismember = DEG_1_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSDismember

// @f4 0x1429bfe20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismember {
extern float DEG_1_BSDismember;
extern float fSmallAngleSpeedS_BSDismember;

void init_Movement_Constants_fSmallAngleSpeedS_BSDismember()
{
    fSmallAngleSpeedS_BSDismember = DEG_1_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismember

// @f4 0x1429bfe40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismember {
extern "C" float fBS2HkScaleSC_BSDismember;
extern "C" float vBS2HkScaleSC_BSDismember;
extern "C" float vBS2HkScaleSC_m128_f32_1_BSDismember;
extern "C" float vBS2HkScaleSC_m128_f32_2_BSDismember;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BSDismember()
{
    float v = fBS2HkScaleSC_BSDismember;
    vBS2HkScaleSC_BSDismember = v;
    vBS2HkScaleSC_m128_f32_1_BSDismember = v;
    vBS2HkScaleSC_m128_f32_2_BSDismember = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismember

// @f4 0x1429bfe70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismember {
extern "C" float fHk2BSScaleSC_BSDismember;
extern "C" float vHk2BSScaleSC_BSDismember;
extern "C" float vHk2BSScaleSC_m128_f32_1_BSDismember;
extern "C" float vHk2BSScaleSC_m128_f32_2_BSDismember;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BSDismember()
{
    float v = fHk2BSScaleSC_BSDismember;
    vHk2BSScaleSC_BSDismember = v;
    vHk2BSScaleSC_m128_f32_1_BSDismember = v;
    vHk2BSScaleSC_m128_f32_2_BSDismember = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismember

// @f4 0x142b61f40
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b61fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember

// @f4 0x142b61fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember

// @f4 0x142b61fc0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember()
{
}

// @f4 0x142b61fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember

// @f4 0x142b61fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember

// @f4 0x142b61ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember

// @f4 0x142b62000
namespace ns_atexit_BGSDismembermentManager_bDisplayCutPlanes {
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
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisplayCutPlanes:Dismemberment".
extern SettingT<INISettingCollection> BGSDismembermentManager_bDisplayCutPlanes;

// Exit-time destructor of the INI setting "bDisplayCutPlanes:Dismemberment".  src: STRING "bDisplayCutPlanes:Dismemberment" (the setting's key)
void DestroyINISetting_bDisplayCutPlanes_Dismemberment()
{
    BGSDismembermentManager_bDisplayCutPlanes.~SettingT();
}
}   // namespace ns_atexit_BGSDismembermentManager_bDisplayCutPlanes

// @f4 0x142b62040
namespace ns_atexit_BGSDismembermentManager_iNumSteps {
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
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "iNumSteps:Dismemberment".
extern SettingT<INISettingCollection> BGSDismembermentManager_iNumSteps;

// Exit-time destructor of the INI setting "iNumSteps:Dismemberment".  src: STRING "iNumSteps:Dismemberment" (the setting's key)
void DestroyINISetting_iNumSteps_Dismemberment()
{
    BGSDismembermentManager_iNumSteps.~SettingT();
}
}   // namespace ns_atexit_BGSDismembermentManager_iNumSteps

// @f4 0x142b62080
namespace ns_atexit_BSDismembermentExtraData_sTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismembermentExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSDismembermentExtraData_sTag() { BSFixedString_dtor(&BSDismembermentExtraData_sTag); }
}   // namespace ns_atexit_BSDismembermentExtraData_sTag

// @f4 0x142b62090
namespace ns_atexit_BSDismembermentLimbExtraData_sTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismembermentLimbExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSDismembermentLimbExtraData_sTag() { BSFixedString_dtor(&BSDismembermentLimbExtraData_sTag); }
}   // namespace ns_atexit_BSDismembermentLimbExtraData_sTag

// @f4 0x142b620a0
namespace ns_atexit_BSDismember_bDebugDismemberments {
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
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDebugDismemberments:General".
extern SettingT<INISettingCollection> BSDismember_bDebugDismemberments;

// Exit-time destructor of the INI setting "bDebugDismemberments:General".  src: STRING "bDebugDismemberments:General" (the setting's key)
void DestroyINISetting_bDebugDismemberments_General()
{
    BSDismember_bDebugDismemberments.~SettingT();
}
}   // namespace ns_atexit_BSDismember_bDebugDismemberments
