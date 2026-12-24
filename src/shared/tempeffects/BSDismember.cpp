// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <cstring>

// @f4 0x1402acc00
namespace ns_lambda_3917b636_operator_call_BSDismember {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BSDismember(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSDismember

// @f4 0x1402acc50
namespace ns_lambda_4b841932_operator_call_BSDismember {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_operator_call_BSDismember(const void* visitor, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BSDismember

// @f4 0x1402acca0
namespace ns_BSDismember_VertexData_dtor {
// Does nothing (an empty override or callback).
void BSDismember_VertexData_dtor()
{
}
}   // namespace ns_BSDismember_VertexData_dtor

// @f4 0x1402ad390
namespace ns_BSDismember_DismemberCSData_ClearBuffers {
// Releases the object's render resources through the renderer: one of kind A (+100), one of kind B (+F0) and six
// of kind C.

struct RenderResources
{
	void BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(void* a_resource);  // release kind A
	void BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_VertexBuffer(void* a_resource);  // release kind B
	void BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(void* a_resource);  // release kind C
};

extern RenderResources BSGraphics_gRenderer;

struct ResourceOwner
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
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	void* resourceB;    // 0F0
	uint64_t unk0F8;    // 0F8
	void* resourceA;    // 100
	void* resourceC0;   // 108
	uint64_t unk110;    // 110
	void* resourceC1;   // 118
	uint64_t unk120;    // 120
	void* resourceC2;   // 128
	void* resourceC3;   // 130
	void* resourceC4;   // 138
	void* resourceC5;   // 140
};

void ResourceOwner::BSDismember_DismemberCSData_ClearBuffers()
{
	BSGraphics_gRenderer.BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(resourceA);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_VertexBuffer(resourceB);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(resourceC0);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(resourceC1);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(resourceC2);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(resourceC3);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(resourceC4);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(resourceC5);
}
}   // namespace ns_BSDismember_DismemberCSData_ClearBuffers

// @f4 0x1402ad440
namespace ns_BSDismember_DismemberCSData_DeleteBuffers {
struct RenderResource;
struct ResourceManager;

extern ResourceManager BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_BSGraphics_VertexBuffer(ResourceManager* manager, RenderResource* resource);
void BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(ResourceManager* manager, RenderResource* resource);

// Owner of a set of render resources registered with the global resource manager.
struct ResourceSet
{
    uint8_t pad000[0xf0];
    RenderResource* primary;    // 0xf0
    uint8_t pad0f8[0x10];
    RenderResource* texture0;   // 0x108
    uint8_t pad110[8];
    RenderResource* texture1;   // 0x118
    uint8_t pad120[8];
    RenderResource* texture2;   // 0x128
    RenderResource* texture3;   // 0x130
    RenderResource* texture4;   // 0x138
    RenderResource* texture5;   // 0x140

    void BSDismember_DismemberCSData_DeleteBuffers();
};

// Hands every resource back to the resource manager.
void ResourceSet::BSDismember_DismemberCSData_DeleteBuffers()
{
    BSGraphics_Renderer_DecRef_BSGraphics_VertexBuffer(&BSGraphics_gRenderer, primary);
    BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(&BSGraphics_gRenderer, texture0);
    BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(&BSGraphics_gRenderer, texture1);
    BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(&BSGraphics_gRenderer, texture2);
    BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(&BSGraphics_gRenderer, texture3);
    BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(&BSGraphics_gRenderer, texture4);
    BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(&BSGraphics_gRenderer, texture5);
}
}   // namespace ns_BSDismember_DismemberCSData_DeleteBuffers

// @f4 0x1402ad4e0
namespace ns_BSDismembermentLimbExtraData_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
};

extern char BSDismembermentLimbExtraData_sTag[];
extern void* BSDismembermentLimbExtraData_vftable[];
void NiExtraData_ctor_void();
void NiExtraData_SetName(Object*, void*);

Object* BSDismembermentLimbExtraData_ctor(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	NiExtraData_ctor_void();
	apThis->pVtable = BSDismembermentLimbExtraData_vftable;
	apThis->u18 = (unsigned int)auiArg1;
	apThis->u1c = (unsigned int)auiArg2;
	NiExtraData_SetName(apThis, BSDismembermentLimbExtraData_sTag);
	return apThis;
}
}   // namespace ns_BSDismembermentLimbExtraData_ctor

// @f4 0x1402ad560
namespace ns_BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart {
// addr: 0x1402ad560
// src: public symbol name, PC_PDB_2019 0x1402ad560

class NiAVObject;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void Delete();

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Delete();
        return count;
    }

    long refCount;
};

class NiAVObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pEntry(arOther.pEntry) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray_1402ad560 : public Allocator, public BSTArrayBase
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

class NiExtraData
{
public:
    virtual ~NiExtraData();

    uint64_t unk08;
    uint64_t unk10;
};

enum LIMB_ENUM
{
    kLimb_None = -1
};

class BSDismembermentExtraData : public NiExtraData
{
public:
    void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM aeBodyPart);

    BSTArray_1402ad560<NiPointer<NiAVObject>, BSTArrayHeapAllocator> LimbObjectsA[16];
};

extern void* TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueNodeDetach(void* pQueue, NiAVObject* pObject);

void BSDismembermentExtraData::BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM aeBodyPart)
{
    BSTArray_1402ad560<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& rArray = LimbObjectsA[aeBodyPart];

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

// @f4 0x1402ad630
namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_DISMEMBERMENT_CREATION_DATA {
struct BGSObjectInstance;

void BGSObjectInstance_ctor_BGSObjectInstance(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);

struct NiMatrix3
{
	__m128 m_pEntry[3];
};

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

struct BGSObjectInstance // src: PDB 1.10.155
{
	void* pObject;
	void* spInstanceData;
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

	BGSObjectInstance_ctor_BGSObjectInstance(&DismemberObject, &aRhs.DismemberObject);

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

// @f4 0x1402ad7b0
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

struct Holder
{
    char pad[0x48];
    Ref* p48;
    Ref* p50;
    Ref* p58;
    Ref* p60;
    char pad68[8];
    Ref* p70;
};

void DISMEMBERMENT_CREATION_DATA_dtor(Holder* h)
{
    Ref* a = h->p70;
    if (a && AtomicDecrement(&a->refs) == 0)
        delete a;
    Ref* b = h->p60;
    if (b && AtomicDecrement(&b->refs) == 0)
        b->DeleteThis();
    Ref* c = h->p58;
    if (c && AtomicDecrement(&c->refs) == 0)
        c->DeleteThis();
    Ref* d = h->p50;
    if (d && AtomicDecrement(&d->refs) == 0)
        d->DeleteThis();
    Ref* e = h->p48;
    if (e && AtomicDecrement(&e->refs) == 0)
        e->DeleteThis();
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_dtor

// @f4 0x1402ad840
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
struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    void operator=(const NiPoint4& p) { Set(p.x, p.y, p.z, p.w); }
};
struct LimbAttachment {
    void* owner;
    void* attachment;
};
extern LimbAttachment& BGSObjectInstance_operator_assign(LimbAttachment*, const LimbAttachment*);
struct LimbRecord {
    NiPoint4 rotation[3];
    float translation[3], scale;
    unsigned handle;
    NiPointer<NiRefObject> objects[4];
    LimbAttachment attachment;
    void* data;
    unsigned parameters[6];
    unsigned char options[8];
};

// src: reasoned from the transform and reference assignments in the limb processing unit
LimbRecord& DISMEMBERMENT_CREATION_DATA_operator_assign(LimbRecord& self, const LimbRecord& src) {
    for (unsigned i = 0; i < 3; ++i)
        self.rotation[i] = src.rotation[i];
    for (unsigned i = 0; i < 3; ++i)
        self.translation[i] = src.translation[i];
    self.scale = src.scale;
    self.handle = src.handle;
    NiRefObject* nx0 = src.objects[0].ptr;
    NiRefObject* od0 = self.objects[0].ptr;
    if (od0 != nx0) {
        if (nx0)
            _InterlockedIncrement(&nx0->refCount);
        self.objects[0].ptr = nx0;
        if (od0)
            od0->DecRef();
    }
    self.objects[1] = src.objects[1];
    self.objects[2] = src.objects[2];
    self.objects[3] = src.objects[3];
    BGSObjectInstance_operator_assign(&self.attachment, &src.attachment);
    self.data = src.data;
    for (unsigned i = 0; i < 6; ++i)
        self.parameters[i] = src.parameters[i];
    for (unsigned i = 0; i < 8; ++i)
        self.options[i] = src.options[i];
    return self;
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_operator_assign

// @f4 0x1402ada70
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

// Spin lock guarding the finalize map. // src: PDB 1.10.155 BSNonReentrantSpinLock
struct BSNonReentrantSpinLock {
    unsigned int uiLock;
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
extern BGSDismembermentManager* BSTSingletonSDMBase_pinstanceS_50;

// Shared sentinel entry an empty scatter table stores as its terminator.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern FinalizeDismembermentMapEntry BSTScatterTableKernel_deadbeef_60;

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
    scatterTable.pTerminator = &BSTScatterTableKernel_deadbeef_60;
    scatterTable.uiSize = 0;
    scatterTable.uiFree = 0;
    scatterTable.uiLastFree = 0;
    scatterTable.pTable = NULL;
}

// Construct the dismemberment manager: register the singleton slot, build the state ring
// and reset the finalize map. // src: PDB 1.10.155 BGSDismembermentManager::BGSDismembermentManager
BGSDismembermentManager* __fastcall BGSDismembermentManager_ctor(BGSDismembermentManager* apManager)
{
    BSTSingletonSDMBase_pinstanceS_50 = apManager;
    BGSDismembermentManager_DismemberStateRing_ctor(&apManager->StateRing);
    apManager->FinalizeDismembermentMapLock.uiLock = 0;
    apManager->FinalizeDismembermentMap.Reset();
    return apManager;
}
}   // namespace ns_BGSDismembermentManager_ctor

// @f4 0x1402adad0
namespace ns_BGSDismembermentManager_dtor {
struct Object;

struct Member8410_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8410];
	Member8410_Object k8410;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_50;
unsigned __int64 BSTScatterTableBase_dtor_BSDismember(void*);

void BGSDismembermentManager_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor_BSDismember(&apThis->k8410);
	unsigned __int64 v0 = r0;
	BSTSingletonSDMBase_pinstanceS_50 = 0;
}
}   // namespace ns_BGSDismembermentManager_dtor

// @f4 0x1402adb30
namespace ns_BGSDismembermentManager_QueueDismemberment {
extern void BGSDismembermentManager_DismemberStateRing_TryPush(void*);
struct S { char pad[0x8c]; int32_t val; char pad2[0xd]; uint8_t flag; };
void BGSDismembermentManager_QueueDismemberment(void* a, S* s)
{
    if (s->val > 0xf && s->flag == 0) return;
    BGSDismembermentManager_DismemberStateRing_TryPush((char*)a + 0x80);
}
}   // namespace ns_BGSDismembermentManager_QueueDismemberment

// @f4 0x1402adb60
namespace ns_BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment {
struct Entry
{
    char pad00[0x40];
    uint32_t id;                // 0x40
    char pad44[0x8c - 0x44];
    uint32_t value;             // 0x8c
};

struct Out;

class Queue
{
public:
    void BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const uint32_t* id, Out* out);

    char pad0000[0x80];
    char lockArea[0x7a00];      // 0x80
    Entry* ring[256];     // 0x7a80
    char pad8280[0x82c0 - 0x8280];
    volatile uint64_t writeIndex;   // 0x82c0
    char pad82c8[0x8340 - 0x82c8];
    uint64_t readIndex;             // 0x8340
    char pad8348[0x8380 - 0x8348];
    int64_t readers;       // 0x8380
};

void BGSDismembermentManager_DismemberStateRing_LockForIteration(char* lockOwner);
uint32_t* BSTObjectArena_Reserve_BSDismember_2(Out* out);

void Queue::BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const uint32_t* id, Out* out)
{
    BGSDismembermentManager_DismemberStateRing_LockForIteration(lockArea);
    for (uint64_t i = readIndex; i != writeIndex; ++i)
    {
        Entry* e = ring[(uint8_t)i];
        if (e->id == *id)
        {
            uint32_t* dst = BSTObjectArena_Reserve_BSDismember_2(out);
            if (dst)
                *dst = e->value;
        }
    }
    _InterlockedDecrement64((long long*)&readers);
}
}   // namespace ns_BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment

// @f4 0x1402adde0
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

        T* entries[Capacity];
        __declspec(align(128)) volatile unsigned int readClaim;
        __declspec(align(128)) volatile unsigned int readCommit;
        __declspec(align(128)) volatile unsigned int writeClaim;
        __declspec(align(128)) volatile unsigned int writeCommit;
    };
}

template <class T>
class BSTSingletonSDMOpStaticBuffer;
template <class T, template <class> class Policy>
class BSTSingletonSDM
{
    uint8_t unknown00;
};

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
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        BSTArray<BSDismember::DismemberCSData*> computeStates; // src: checked for pending writes
        uintptr_t unknownB8, unknownC0, unknownC8, unknownD0, unknownD8;
    };

    // src: PC_PDB_2019. The slot and counter names describe the queue operations.
    class DismemberStateRing
    {
    public:
        BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> freeStates;
        DismemberState statePool[128];
        DismemberState* queuedStates[256];
        __declspec(align(64)) volatile int64_t reserved;
        __declspec(align(64)) volatile int64_t published;
        __declspec(align(64)) volatile int64_t processed;
        __declspec(align(64)) volatile int64_t consumed;
        __declspec(align(64)) volatile int64_t iterationLock;

        bool TryConsume()
        {
            const bool locked = _InterlockedCompareExchange64(&iterationLock, 0x1000000000000000LL, 0) == 0;
            if (!locked)
                return false;

            uint64_t slot = consumed;
            slot &= 255;
            queuedStates[slot] = nullptr;
            _mm_mfence();
            ++consumed;
            _InterlockedExchange64(&iterationLock, 0);
            return true;
        }
    };

    void ApplyPostDismemberment(DismemberState& state); // src: PC_PDB_2019 0x1402b06b0
    DismemberStateRing StateRing;
};

// src: PC_PDB_2019 0x1402adde0
void BGSDismembermentManager::ProcessQueuedPostDismemberments()
{
    const int64_t processed = StateRing.processed;
    if (StateRing.consumed == processed)
        return;

    int fencePending = 0;
    uint64_t slot = StateRing.consumed;
    slot &= 255;
    DismemberState* state = StateRing.queuedStates[slot];
    state->computeStates.VisitUntil(BSDismember::PendingWriteVisitor(fencePending));

    if (fencePending)
        return;

    DismemberStateRing& ring = StateRing;
    if (ring.TryConsume()) {
        ApplyPostDismemberment(*state);
        state->~DismemberState();
        ring.freeStates.Add(state);
    }
}
}   // namespace ns_BGSDismembermentManager_ProcessQueuedPostDismemberments

// @f4 0x1402af2a0
namespace ns_BGSDismembermentManager_RemoveStumpAndMeatCuff {
struct Object;
struct Arg;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    uint32_t* value;
    Arg* arg;
};

void BSVisit_TraverseScenegraphGeometries_lambda_10018551(Target* target, Pack* pack);

// Runs the worker on the target with the argument and value.
void BGSDismembermentManager_RemoveStumpAndMeatCuff(Object* object, Arg* arg, Target* target, uint32_t value)
{
    Pack pack = { &value, arg };
    BSVisit_TraverseScenegraphGeometries_lambda_10018551(target, &pack);
}
}   // namespace ns_BGSDismembermentManager_RemoveStumpAndMeatCuff

// @f4 0x1402af9e0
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

// @f4 0x1402afae0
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

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager_DismemberState(void *self, void *apElement);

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
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager_DismemberState(&Free, pState);
  DismemberState **ppBegin = PendingA;
  DismemberState **ppEnd = ppBegin + 256;
  for (DismemberState **ppPending = ppBegin; ppPending != ppEnd; ++ppPending)
    *ppPending = 0;
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_ctor

// @f4 0x1402afe90
namespace ns_BGSDismembermentManager_DismemberStateRing_DeallocateState {
void BGSDismembermentManager_DismemberState_dtor(void*, void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager_DismemberState(void*, void*);

void BGSDismembermentManager_DismemberStateRing_DeallocateState(void* apArg1, void* apArg2)
{
    BGSDismembermentManager_DismemberState_dtor(apArg2, apArg2);
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager_DismemberState(apArg1, apArg2);
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_DeallocateState

// @f4 0x1402afed0
namespace ns_BGSDismembermentManager_DismemberStateRing_LockForIteration {
// addr: 0x1402afed0
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
struct Manager { uint8_t pad[0x8300]; volatile int64_t lock; };
// src: reasoned lock acquire with backoff
void BGSDismembermentManager_DismemberStateRing_LockForIteration(Manager* self)
{
    const uint64_t mask = 0xefffffffffffffffULL;
    uint32_t spins = 0;
    uint64_t exp = self->lock & mask;
    uint64_t old = _InterlockedCompareExchange64(&self->lock, exp + 1, exp);
    while (old != exp) {
        uint32_t ms;
        if (spins < 10000) { ++spins; ms = 0; }
        else ms = 1;
        Sleep(ms);
        exp = old & mask;
        old = _InterlockedCompareExchange64(&self->lock, exp + 1, exp);
    }
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_LockForIteration

// @f4 0x1402aff70
namespace ns_BGSDismembermentManager_CollectShapes {
// Runs the visit BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb over the source's container with a context made of the arguments, then reports
// whether the result collected anything.

struct VisitResult
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t count;  // 10
};

struct VisitSource
{
	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint64_t unk20;     // 20
	uint64_t unk28;     // 28
	uint64_t unk30;     // 30
	uint64_t unk38;     // 38
	uint64_t unk40;     // 40
	void* container;    // 48
};

struct VisitContext
{
	uint32_t* filter;      // 00
	VisitSource* source;   // 08
	void* data;            // 10
	VisitResult* result;   // 18
};

void BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(void* a_container, VisitContext* a_context);

struct VisitRunner
{
	bool BGSDismembermentManager_CollectShapes(VisitSource* a_source, void* a_data, VisitResult* a_result, uint32_t a_filter);
};

bool VisitRunner::BGSDismembermentManager_CollectShapes(VisitSource* a_source, void* a_data, VisitResult* a_result, uint32_t a_filter)
{
	VisitContext context = { &a_filter, a_source, a_data, a_result };
	BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(a_source->container, &context);
	return a_result->count ? true : false;
}
}   // namespace ns_BGSDismembermentManager_CollectShapes

// @f4 0x1402affc0
namespace ns_BGSDismembermentManager_FindValidOffset {
// Shared float constant read at the start of the function.
extern float real_7f7fffff;

// Callee taking a context pointer, a parameter record and a value.
void BSTArray_ForEach_lambda_49bfad98(void* context, void* record, uint64_t value);

// Forwards the value and the extra argument to BSTArray_ForEach_lambda_49bfad98 through a record of references
// and returns the flag the callee sets.
bool BGSDismembermentManager_FindValidOffset(void* unused, void* ref, uint64_t value, void* context, uint64_t extra)
{
    float scale = real_7f7fffff;
    bool done = false;

    uint64_t args[5] = {
        value,
        (uint64_t)&ref,
        extra,
        (uint64_t)&scale,
        (uint64_t)&done,
    };

    BSTArray_ForEach_lambda_49bfad98(context, args, value);
    return done;
}
}   // namespace ns_BGSDismembermentManager_FindValidOffset

// @f4 0x1402b1bd0
namespace ns_lambda_d1aa72aa_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d1aa72aa_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_d1aa72aa_operator_call

// @f4 0x1402b1c00
namespace ns_lambda_8c41bdda_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8c41bdda_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_8c41bdda_operator_call

// @f4 0x1402b1c20
namespace ns_BSDismember_AttachSkinPart_BSGeometry_NiNode {
class NiRTTI;
class NiCloningProcess;

extern void BSTScatterTableBase_dtor_BGSGrassManager_2(void *self) throw();
extern void BSTScatterTableBase_dtor_BGSGrassManager(void *self) throw();
extern char BSTScatterTableKernel_deadbeef_38;
extern char BSTScatterTableKernel_deadbeef_39;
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
  CloneMap() throw() : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_38), entries(0) {}
  ~CloneMap() throw() { BSTScatterTableBase_dtor_BGSGrassManager(this); }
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
      : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_39), entries(0) {}
  ~ProcessedMap() throw() { BSTScatterTableBase_dtor_BGSGrassManager_2(this); }
};
class NiCloningProcess {
public:
  void *pad;
  CloneMap cloneMap;
  void *pad2;
  ProcessedMap processMap;
  unsigned copyType;
  unsigned char appendChar;
  NiPoint3 scale;
  NiCloningProcess() throw() : copyType(NiObjectNET_ms_eCopyType), appendChar(NiObjectNET_ms_cAppendCharacter) {
    scale.x = NiPoint3_UNIT_ALL.x;
    scale.y = NiPoint3_UNIT_ALL.y;
    scale.z = NiPoint3_UNIT_ALL.z;
  }
};

class NiAVObject;
class NiNode;
class BSGeometry;
namespace BSSkin {
class Instance {
public:
  char pad00[0x10];
  NiAVObject **bones;   // 0x10
  unsigned boneCapacity;
  unsigned pad1c;
  unsigned boneCount;   // 0x20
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
extern int lambda_95892aa1_operator_call(const AttachBone &arVisit, NiAVObject *const &apBone) throw();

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
    NiAVObject **begin = pskin->boneCount == 0 ? 0 : pskin->bones;
    NiAVObject **end = pskin->boneCount == 0 ? 0 : pskin->bones + pskin->boneCount;
    for (; begin != end; ++begin) {
      if (lambda_95892aa1_operator_call(visit, *begin) != 1)
        break;
    }
    pskin->pRootParent = apRoot;
    apRoot->AttachChild(apGeom, true);
  }
}
}
}   // namespace ns_BSDismember_AttachSkinPart_BSGeometry_NiNode

// @f4 0x1402b1da0
namespace ns_lambda_95892aa1_operator_call {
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

struct SegmentLookup;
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

    bool BSFlattenedBoneTree_GetBoneByName(const void* key, SegmentLookup& lookup);
};

struct SegmentLookup {
    Geometry* geometry;  // +0x00
    int32_t segment;     // +0x08

    SegmentLookup() : geometry(0), segment(-1) {}
    void Release()
    {
        Geometry* current = geometry;
        if (current) {
            long remaining = _InterlockedDecrement(&current->refCount);
            if (remaining == 0)
                current->DeleteThis();
        }
    }

    RenderProperty* GetProperty() const
    {
        RenderProperty* property = &NiTransform_IDENTITY;
        if (geometry) {
            if (segment >= 0) {
                Segment& entry = geometry->segments[segment];
                if (entry.replacement)
                    property = entry.replacement;
                else
                    property = &entry.property;
            } else {
                property = geometry;
            }
        }
        return property;
    }
};

struct GeometryItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t key;  // +0x10
};

struct GeometryTable {
    uint64_t unk00;
    uint64_t unk08;
    Geometry** geometries;        // +0x10
    uint64_t unk18;
    uint64_t unk20;
    RenderProperty** properties;  // +0x28

    void Set(uint32_t index, Geometry* geometry)
    {
        geometries[index] = geometry;
        properties[index] = geometry;
    }
};

struct CollectGeometryVisitor {
    Geometry** geometry;     // +0x00
    GeometryTable** table;   // +0x08
    uint32_t* index;         // +0x10

    uint32_t lambda_95892aa1_operator_call(GeometryItem* const& item);
};

uint32_t CollectGeometryVisitor::lambda_95892aa1_operator_call(GeometryItem* const& item)
{
    GeometryItem* current = item;
    SegmentLookup lookup;
    if (current) {
        if ((*geometry)->BSFlattenedBoneTree_GetBoneByName(&current->key, lookup)) {
            if (lookup.segment < 0) {
                (*table)->Set(*index, lookup.geometry);
            } else {
                (*table)->Set(*index, 0);
                (*table)->properties[*index] = lookup.GetProperty();
            }
        } else {
            (*table)->Set(*index, *geometry);
        }
    } else {
        (*table)->Set(*index, *geometry);
    }
    ++*index;
    lookup.Release();
    return 1;
}
}   // namespace ns_lambda_95892aa1_operator_call

// @f4 0x1402b1ef0
namespace ns_BSDismember_AttachSkinPart_NiNode_NiNode {
// src: PC_PDB_2019 0x1402b1ef0
// Private layouts: the shared headers do not define these game types yet.
struct NiObject;
class NiNode;

void BSTScatterTableBase_dtor_BGSGrassManager_2(void* table) throw();
void BSTScatterTableBase_dtor_BGSGrassManager(void* table) throw();

extern uint32_t NiObjectNET_ms_eCopyType;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern char BSTScatterTableKernel_deadbeef_38;
extern char BSTScatterTableKernel_deadbeef_39;

struct ScatterTableBool {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableBool() : size(0), freeCount(0), freeIdx(0), sentinel(&BSTScatterTableKernel_deadbeef_39), entries(0) {}
};

struct ScatterTableObject {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableObject() : size(0), freeCount(0), freeIdx(0), sentinel(&BSTScatterTableKernel_deadbeef_38), entries(0) {}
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
	NiAVObject** data;
	uint16_t capacity;
	uint16_t size;
	uint16_t firstEmpty;
	uint16_t growBy;
};

class BSGeometry;

class NiAVObject {
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual BSGeometry* GetAsBSGeometry() throw();
	uint64_t field08;
	uint64_t field10;
	uint64_t field18;
	uint64_t field20;
	uint64_t field28;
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
	uint64_t field100;
	uint64_t field108;
	uint64_t field110;
	uint64_t field118;
};

class NiNode : public NiAVObject {
public:
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void AttachChild(NiAVObject* child, bool firstAvail) throw();
	NiTObjectArray children;
};

struct BoneArray {
	NiAVObject** data;
	uint32_t capacity;
	uint32_t pad;
	uint32_t size;
	uint32_t pad2;

	NiAVObject** begin() { return data; }
	NiAVObject** end() { return data + size; }
};

class BSSkin {
public:
	class Instance;
};

class BSSkin::Instance {
public:
	uint64_t field00;
	uint64_t field08;
	BoneArray bones;
	uint64_t field28;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	NiNode* rootParent;

	BSSkin::Instance* MakeClone(NiCloningProcess& process) throw();
};

class BSGeometry : public NiAVObject {
public:
	uint64_t geomField120;
	uint64_t geomField128;
	uint64_t geomField130;
	uint64_t geomField138;
	BSSkin::Instance* skinInstance;

	void SetSkinInstance(BSSkin::Instance* skin) throw();
};

int lambda_95892aa1_operator_call(void* closure, NiAVObject** bone) throw();

struct AttachClosure {
	NiNode** parent;
	BSSkin::Instance** skin;
	int* counter;
};

inline NiAVObject** FindFirstFailure(NiAVObject** first, NiAVObject** last, AttachClosure& closure) {
	for (; first != last; ++first) {
		if (lambda_95892aa1_operator_call(&closure, first) != 1)
			break;
	}
	return first;
}

// src: PC_PDB_2019 0x1402b1ef0
void AttachSkinPart(NiNode* apSource, NiNode* apParent) {
	for (unsigned int i = 0; i < apSource->children.size; i++) {
		NiAVObject* child = apSource->children.data[i];
		if (!child)
			continue;
		BSGeometry* geom = child->GetAsBSGeometry();
		if (!geom)
			continue;
		BSSkin::Instance* skin = geom->skinInstance;
		NiNode* parent = apParent;
		if (!skin)
			continue;
		NiCloningProcess process;
		skin = skin->MakeClone(process);
		geom->SetSkinInstance(skin);
		int counter = 0;
		AttachClosure closure = { &parent, &skin, &counter };
		NiAVObject** first = 0;
		NiAVObject** last;
		if (skin->bones.size)
			first = skin->bones.begin();
		if (!skin->bones.size)
			last = 0;
		else
			last = skin->bones.end();
		FindFirstFailure(first, last, closure);
		skin->rootParent = parent;
		parent->AttachChild(geom, true);
		BSTScatterTableBase_dtor_BGSGrassManager_2(&process.processMap);
		BSTScatterTableBase_dtor_BGSGrassManager(&process.cloneMap);
	}
}
}   // namespace ns_BSDismember_AttachSkinPart_NiNode_NiNode

// @f4 0x1402b3020
namespace ns_lambda_a2c6cc6d_operator_call {
void* NiObjectNET_GetExtraData(void* object, const void* typeInfo);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(void* owner, uint32_t index);
extern uint8_t BSDismembermentExtraData_sTag;

int lambda_a2c6cc6d_operator_call(void* unused, void* object)
{
    void* owner = 0;
    if (object != 0) {
        owner = NiObjectNET_GetExtraData(object, &BSDismembermentExtraData_sTag);
        if (owner != 0) {
            for (uint32_t i = 0; i < 16; i++) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(owner, i);
            }
        }
    }
    return 0;
}
}   // namespace ns_lambda_a2c6cc6d_operator_call

// @f4 0x1402b3090
namespace ns_lambda_a2c6cc6d_helper_func_cdecl {
struct ExtraKey;
extern ExtraKey BSDismembermentExtraData_sTag;

struct ExtraBlock;
ExtraBlock* NiObjectNET_GetExtraData(void* object, const ExtraKey* key);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(ExtraBlock* block, uint32_t slot);

// Resets all 16 slots of the object's extra block, if it has one.
uint32_t lambda_a2c6cc6d_helper_func_cdecl(void* object) {
    if (object) {
        ExtraBlock* block = NiObjectNET_GetExtraData(object, &BSDismembermentExtraData_sTag);
        if (block) {
            for (uint32_t i = 0; i < 16; ++i) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(block, i);
            }
        }
    }
    return 0;
}
}   // namespace ns_lambda_a2c6cc6d_helper_func_cdecl

// @f4 0x1402b3120
namespace ns_lambda_2c9595df_operator_call {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Object;
void FinalizeDismembermentForActor_BSDismember(uint32_t* key, Object* object);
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

int lambda_2c9595df_operator_call(void* unused, uint32_t* key, Object* object)
{
    uint32_t copy = *key;
    FinalizeDismembermentForActor_BSDismember(&copy, object);
    if (object)
    {
        FinalizeDismembermentData_dtor(object);
        Object::operator delete(object);
    }
    return true;
}
}   // namespace ns_lambda_2c9595df_operator_call

// @f4 0x1402b31a0
namespace ns_lambda_c90618e4_operator_call {
uint64_t BSGraphics_Renderer_IsBufferWritePending(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

bool lambda_c90618e4_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    const uint64_t callResult1 = BSGraphics_Renderer_IsBufferWritePending(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(static_cast<uint8_t>(callResult1));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    return value6 == 0;
}
}   // namespace ns_lambda_c90618e4_operator_call

// @f4 0x1402b3200
namespace ns_lambda_ec2ceb63_operator_call {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* key);
extern "C" void* BSDismembermentLimbExtraData_sTag;

struct Cls {
    void** unk00;
    uint8_t* unk08;
};

struct Inner {
    uint8_t unk00[0x8c];
    uint32_t unk8c;
};

struct Found {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_ec2ceb63_operator_call(Cls* self, void* obj)
{
    void* found = NiObjectNET_GetExtraData(obj, &BSDismembermentLimbExtraData_sTag);
    if (found != nullptr) {
        Inner* inner = reinterpret_cast<Inner*>(self->unk08);
        if (reinterpret_cast<Found*>(found)->unk18 == inner->unk8c) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* newPtr = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
            void** slot = self->unk00;
            void* oldPtr = *slot;
            if (oldPtr != newPtr) {
                if (newPtr != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted*>(newPtr)->refCount);
                }
                *slot = newPtr;
                if (oldPtr != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(oldPtr)->refCount) == 0) {
                        void** vtbl2 = *reinterpret_cast<void***>(oldPtr);
                        reinterpret_cast<void(*)(void*)>(vtbl2[1])(oldPtr);
                    }
                }
            }
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_lambda_ec2ceb63_operator_call

// @f4 0x1402b3290
namespace ns_lambda_1d4dc538_operator_call {
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* self);
extern "C" void BSDismember_DismemberCSData_DeleteBuffers(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x1f0];
    void* unk_1f0;
};

extern "C" int lambda_1d4dc538_operator_call(void* self, Cls* obj)
{
    BSDismember_DismemberCSData_ClearBuffers(obj);
    BSDismember_DismemberCSData_DeleteBuffers(obj);

    void* p = obj->unk_1f0;
    if (p != nullptr) {
        obj->unk_1f0 = nullptr;
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(p) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(p);
        }
    }

    void* q = obj->unk_1f0;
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

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    return 1;
}
}   // namespace ns_lambda_1d4dc538_operator_call

// @f4 0x1402b3360
namespace ns_lambda_c4d368fb_operator_call {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item;
struct Inner
{
    void* cap;
};
extern "C" int lambda_b5afb8ab_operator_call(Inner* self, Item** apItem);
struct ItemArray
{
    uint8_t pad[0x10];
    Item** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry
{
    uint8_t pad[0x140];
    ItemArray* skin;
};
struct Outer
{
    void* cap;
};
int lambda_c4d368fb_operator_call(Outer* self, Geometry* apGeoemtry)
{
    ItemArray* skin = apGeoemtry->skin;
    if (skin) {
        Inner fn = { self->cap };
        Item** it = skin->count == 0 ? 0 : skin->data;
        Item** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (lambda_b5afb8ab_operator_call(&fn, it) != 1)
                break;
        }
    }
    return 0;
}
}   // namespace ns_lambda_c4d368fb_operator_call

// @f4 0x1402b33f0
namespace ns_lambda_ecf340cc_operator_call {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item;
struct Inner
{
    void* cap;
};
extern "C" int lambda_da660c44_operator_call(Inner* self, Item** apItem);
struct ItemArray
{
    uint8_t pad[0x10];
    Item** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry
{
    uint8_t pad[0x140];
    ItemArray* skin;
};
struct Outer
{
    void* cap;
};
int lambda_ecf340cc_operator_call(Outer* self, Geometry* apGeoemtry)
{
    ItemArray* skin = apGeoemtry->skin;
    if (skin) {
        Inner fn = { self->cap };
        Item** it = skin->count == 0 ? 0 : skin->data;
        Item** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (lambda_da660c44_operator_call(&fn, it) != 1)
                break;
        }
    }
    return 0;
}
}   // namespace ns_lambda_ecf340cc_operator_call

// @f4 0x1402b3490
namespace ns_lambda_d62e5c9d_operator_call {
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

struct FixedString
{
    const char* text;
};

extern FixedString BSDismember_BSShaderDismembermentExtraData_sTag;

AttachmentList* NiObjectNET_GetExtraData(SceneObject* object, const FixedString& name);
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(AttachmentList* list, uint32_t index, AttachmentValue* value);
void BSDismember_AttachSkinPart(SceneObject* object, ObjectUpdate* update);

struct ObjectAttachmentVisitor
{
    AttachmentValue* const* value;
    ObjectUpdate* const* update;

    uint32_t lambda_d62e5c9d_operator_call(SceneObject* object) const;
};

uint32_t ObjectAttachmentVisitor::lambda_d62e5c9d_operator_call(SceneObject* object) const
{
    AttachmentList* attachments = NiObjectNET_GetExtraData(object, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (attachments && attachments->count > 0)
    {
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(attachments, 0, *value);
    }

    BSDismember_AttachSkinPart(object, *update);
    return 0;
}
}   // namespace ns_lambda_d62e5c9d_operator_call

// @f4 0x1402b3510
namespace ns_lambda_4d6011ae_operator_call {
// One geometry of a dismemberment pass together with the skin part it belongs to.
// src: reasoned
struct DismemberGeometryPair {
    void* geometry;  // 0
    void* skinPart;  // 8
};

// src: PDB 1.10.155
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

int lambda_4d6011ae_operator_call(DismemberGeometryPair* pair, void* shape)
{
    BSShaderDismembermentExtraData* extraData =
        (BSShaderDismembermentExtraData*)NiObjectNET_GetExtraData(shape, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (extraData != nullptr && extraData->kHitDataSize > 0)
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(extraData, 0, *(void**)pair->geometry);
    BSDismember_AttachSkinPart(shape, *(void**)pair->skinPart);
    return 0;
}
}   // namespace ns_lambda_4d6011ae_operator_call

// @f4 0x1402b3580
namespace ns_lambda_b5afb8ab_operator_call {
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
    Object4* m0;
    int lambda_b5afb8ab_operator_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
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

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry_BSDismember_2(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_BSFixedString(void*, void*);
void BSFixedString_dtor(void*);

int Object2::lambda_b5afb8ab_operator_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor_char(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        BSTBTreePolicy_InsertEntry_BSDismember_2(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_BSFixedString(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return 1u;
}
}   // namespace ns_lambda_b5afb8ab_operator_call

// @f4 0x1402b36f0
namespace ns_lambda_da660c44_operator_call {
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
    Object4* m0;
    int lambda_da660c44_operator_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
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

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry_BSDismember_2(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_BSFixedString(void*, void*);
void BSFixedString_dtor(void*);

int Object2::lambda_da660c44_operator_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor_char(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        BSTBTreePolicy_InsertEntry_BSDismember_2(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_BSFixedString(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return 1u;
}
}   // namespace ns_lambda_da660c44_operator_call

// @f4 0x1402b3870
namespace ns_lambda_1047db3c_operator_call {
extern unsigned char BSFlattenedBoneTree_ms_RTTI[];
void BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(__int64, __int64);
unsigned char Actor_IsSkinnedToLimb(__int64, __int64, int);

struct FilterFlag
{
    uint8_t value;
};

int lambda_1047db3c_operator_call(__int64 arg1, __int64 arg2)
{
    __int64 vtable;
    __int64 target;
    __int64 self;
    __int64 objVtable;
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
    target = arg2;
    self = arg1;
    if (arg2 != *(__int64*)((char*)vtable + 80)) {
        if (arg2 != 0) {
            objVtable = *(__int64*)arg2;
            obj = arg2;
            virtualResult = ((__int64 (*)(__int64))(*(__int64*)((char*)objVtable + 16)))(obj);
            tagAddress = (__int64)BSFlattenedBoneTree_ms_RTTI;
            if (virtualResult == tagAddress) goto done;
        }
        field10 = *(__int64*)((char*)self + 16);
        targetCopy = target;
        limbNode = *(__int64*)field10;
        field8 = *(__int64*)((char*)self + 8);
        limbIndex = *(unsigned char*)((char*)limbNode + 288);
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
}   // namespace ns_lambda_1047db3c_operator_call

// @f4 0x1402b3900
namespace ns_lambda_0f436a40_operator_call {
struct Frame {
    __int64 pad0[3]; // +0x0
    volatile int count; // +0x18
};
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

void BSTBTreePolicy_InsertEntry_BSDismember(__int64, __int64, __int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 BSTObjectArenaScrapAlloc_Allocate(__int64, int);

int lambda_0f436a40_operator_call(__int64 a0, __int64 a1)
{
    Frame lframe;
    __int64 v_lh3;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    int v_lh1;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    __int64 v1048;
    __int64 v1053;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int v1065;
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
    v_lh3 = (__int64)((__int64)(a1));
    if ((__int64)(a1) != (__int64)0) {
        t2 = (__int64)((__int64)&*(int*)((char*)((__int64)(a1)) + 8));
        t4 = (int)_InterlockedIncrement((long*)(t2));
    }
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1005 = (unsigned int)((unsigned int)0);
    if ((__int64)*(__int64*)((char*)(v1004) + 16) == v1005) {
        v1006 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)(*(__int64*)((char*)(v1006) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1007);
        } else {
            v1008 = (unsigned int)((int)128);
            v1009 = (__int64)(v1004);
            v1014 = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1009), (int)((int)(v1008)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1006 = (__int64)(v1014);
        }
        *(int*)((char*)(v1006) + 104) = (int)((unsigned int)(v1005));
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1006);
        *(__int64*)((char*)(v1006) + 48) = (__int64)(v1005);
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
    v1024 = (__int64)((__int64)&v_lh0);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1024);
    v1025 = (__int64)((__int64)&lframe + (__int64)16);
    v1026 = (__int64)((__int64)&lframe);
    v1027 = (__int64)((__int64)&v_lh3);
    v1028 = (__int64)((__int64)&v_lh1);
    v1029 = (__int64)((__int64)&v_lh3);
    v1030 = (__int64)(v1023);
    v1031 = (__int64)(v1004);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1005);
    v_lh1 = (int)((unsigned int)(v1005));
    *(int*)((char*)((__int64)&lframe) + 24) = (int)((int)1);
    BSTBTreePolicy_InsertEntry_BSDismember((__int64)(v1031), (__int64)(v1030), (__int64)(v1028), (__int64)(v1026), (__int64)(v1029), (__int64)(v1027), (__int64)(v1025), (unsigned char)((unsigned char)(v1005)));
    if (v_lh1 != (int)((unsigned int)(v1005))) {
        v1045 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1045 != (__int64)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1045) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1046);
        } else {
            v1047 = (unsigned int)((int)128);
            v1048 = (__int64)(v1004);
            v1053 = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1048), (int)((int)(v1047)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1045 = (__int64)(v1053);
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
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1045);
    }
    v1065 = (unsigned int)(lframe.count);
    v1066 = (((__int64*)&lframe)[0]);
    *(int*)((char*)(v1004) + 8) += (int)(v1065);
    if (v1066 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1067 = (__int64)(*(__int64*)((char*)(v1066)));
            ((vc0*)(v1066))->s1();
        }
    }
    v1081 = (__int64)(v_lh3);
    if (v1081 != (__int64)0) {
        t32 = (__int64)((__int64)&*(int*)((char*)(v1081) + 8));
        t34 = (int)_InterlockedDecrement((long*)(t32));
        if (t34 == (int)0) {
            v1082 = (__int64)(*(__int64*)((char*)(v1081)));
            ((vc1*)(v1081))->s1();
        }
    }
    v1096 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1096));
}
}   // namespace ns_lambda_0f436a40_operator_call

// @f4 0x1402b3a70
namespace ns_lambda_e74b430e_operator_call {
struct Context;
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Part* part;
};

// Handles the owner's part, if any; continues with 0.
int lambda_e74b430e_operator_call(Context* context, Owner* owner)
{
    if (owner->part)
        BSSkin_Instance_MakeBonesReal(owner->part);
    return 0;
}
}   // namespace ns_lambda_e74b430e_operator_call

// @f4 0x1402b3aa0
namespace ns_lambda_e74b430e_helper_func_cdecl {
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Part* part;

    int lambda_e74b430e_helper_func_cdecl();
};

// Handles the part, if any.
int Owner::lambda_e74b430e_helper_func_cdecl()
{
    if (part)
        BSSkin_Instance_MakeBonesReal(part);
    return 0;
}
}   // namespace ns_lambda_e74b430e_helper_func_cdecl

// @f4 0x1402b4090
namespace ns_lambda_9eb2dc37_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    uint8_t pad8[0x8];
    Object3* m10;
    void* m18;
    void* m20;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    uint8_t pad0[0x40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > m40;
    uint8_t pad44[0xc];
    Object5* m50;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void unk0();
    virtual void* unk8();
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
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

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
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
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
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
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

extern float real_7f7fffff;
extern "C" void* BSDismember_GetReferencePoseForBone_Actor_BSFixedString_NiTransform(void*, void*, void*);
extern "C" void* BSTArray_ForEach_lambda_49bfad98(void*, void*);

int lambda_9eb2dc37_operator_call(Object* apArg1, Object4* apArg2)
{
    StackObj28 tmp;
    void* tmp2;
    float tmp3;
    unsigned char tmp4;
    tmp.m0 = apArg1->m10;
    tmp3 = real_7f7fffff;
    tmp.m8 = &tmp2;
    void* value = apArg1->m18;
    tmp.m10 = apArg1->m20;
    tmp2 = apArg2;
    tmp.m18 = &tmp3;
    tmp.m20 = &tmp4;
    tmp4 = 0;
    BSTArray_ForEach_lambda_49bfad98(value, &tmp);
    apArg1->m0->m0 = tmp4;
    if (apArg1->m0->m0 != 0)
    {
        if ((void*)apArg1->m10->m50 != (void*)apArg2)
        {
            Object3* value6 = apArg1->m10;
            Object5* value7 = apArg1->m10->m50;
            if (apArg2 != 0)
            {
                void* value4 = apArg1->m10;
                void* value5 = apArg1->m10->m50;
                _InterlockedIncrement((long*)&apArg2->m8);
                value6 = (Object3*)value4;
                value7 = (Object5*)value5;
            }
            value6->m50 = (Object5*)apArg2;
            if (value7 != 0)
            {
                if (_InterlockedDecrement((long*)&value7->m8) == 0)
                {
                    value7->unk8();
                }
            }
        }
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorHandle = apArg1->m10->m40;
        NiPointer<TESObjectREFR> spactorhandle;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorHandle, spactorhandle);
        BSDismember_GetReferencePoseForBone_Actor_BSFixedString_NiTransform((spactorhandle->cFormType == 0x41 ? (void*)spactorhandle.m_pObject : 0), &apArg1->m10->m50->m10, apArg1->m10);
        BSHandleRefObject* sub = static_cast<BSHandleRefObject*>(spactorhandle.m_pObject);
        sub->DecRefCount();
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_9eb2dc37_operator_call

// @f4 0x1402b4a20
namespace ns_lambda_18a1f8d4_operator_call {
extern "C" unsigned char BSGraphics_gRenderer[];

extern "C" void BSGraphics_Renderer_ReadBackStructuredBuffer(void* __restrict a, void* b, void* c, uint32_t d, uint32_t e);
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* __restrict p);
extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* p, uint32_t a);
extern "C" void BSGeometrySegmentData_DisableSegment(void* p, uint32_t a, uint32_t b, bool c);

int lambda_18a1f8d4_operator_call(uint64_t* __restrict a1, intptr_t a2)
{
    int ret_p2;
    uint32_t n;
    BSGraphics_Renderer_ReadBackStructuredBuffer(BSGraphics_gRenderer, *(void**)(a2 + 0x100), (void*)(0x60 + a2), 0x70, 1u);
    *(uint32_t*)(a2 + 0xf8) = *(uint32_t*)(a2 + 0xc0);
    BSDismember_DismemberCSData_ClearBuffers((void*)a2);
    int32_t v = *(uint32_t*)(0x9c + a2);
    if (v != 255)
        *(uint32_t*)*a1 = v;
    void* p = *(void**)(a2 + 0x1f0);
    void* geom;
    geom = ((void* (*)(void*))(*(void***)p)[0x1d8 / 8])(p);

    auto t1 = *(1 + a1);
    n = BSGeometrySegmentData_GetSubSegmentCount(geom, *(uint32_t*)(t1 + 0x94));
    if (n != 0) {
        uint32_t i = 0;
        uint32_t mask = 1;
        for (; i < n; ++i) {
            if (*(uint32_t*)(a2 + 0x98) & mask)
                BSGeometrySegmentData_DisableSegment(geom, *(uint32_t*)(*(a1 + 1u) + 0x94), i, false);
            mask = (mask << 1) | (mask >> 31);
        }
    } else if (*(uint32_t*)(a2 + 0x98) > 0) {
        BSGeometrySegmentData_DisableSegment(geom, *(uint32_t*)(*(1 + a1) + 0x94), 0xff, false);
    }
    return 1;
}
}   // namespace ns_lambda_18a1f8d4_operator_call

// @f4 0x1402b6f20
namespace ns_lambda_ee2718ad_operator_call {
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
  Row rotation[3];
  Point translate;
  float scale;
  Transform() : scale(1.0f) {}
  void assign(const Transform &t) {
    rotation[0].assign(t.rotation[0]);
    rotation[1].assign(t.rotation[1]);
    rotation[2].assign(t.rotation[2]);
    translate.assign(t.translate);
    scale = t.scale;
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
struct Entry {
  Geometry *geometry;
  Transform first, second;
  AlignedPoint start, end;
  bool active;
};
struct SceneState {
  char sceneData[0x8440];
  Point start;
  float unused;
  Point end;
};
struct Settings {
  char data[0x84];
  float nearValue, farValue;
};
struct Context {
  Point *location;
  SceneState *scene;
  Point *dimensions;
  Settings *settings;
  void **material;
  void **destination;
};
struct Instance {
  Transform first, second;
  Point start, location, end, sceneStart, sceneEnd;
  void *material;
  float radius, nearValue, farValue;
  bool enabled;
};
struct Visitor {
  Instance *instance;
  bool *active;
  Settings *settings;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(Geometry *, Visitor *);
extern void BSGeometrySegmentData_EnableAllSegments(void *);
extern void BSDismember_AttachSkinPart(Geometry *, void *);
int lambda_ee2718ad_operator_call(Context *context, Entry *entry) {
  Geometry *geometry = entry->geometry;
  unsigned __int64 flags = geometry->shader->flags;
  if ((flags & (1ULL << 47)) > 0 || (flags & (1ULL << 40)) > 0) {
    Instance instance;
    instance.start = entry->start;
    instance.location =
        Point(context->location->x, context->location->y, context->location->z);
    instance.end = Point(entry->end.x, entry->end.y, entry->end.z);
    instance.sceneStart =
        Point(context->scene->start.x, context->scene->start.y,
              context->scene->start.z);
    instance.sceneEnd = Point(context->scene->end.x, context->scene->end.y,
                              context->scene->end.z);
    instance.radius = (context->dimensions->y + context->dimensions->z) * 0.5f;
    instance.nearValue = context->settings->nearValue;
    instance.material = *context->material;
    instance.farValue = context->settings->farValue;
    instance.first.assign(entry->first);
    instance.second.assign(entry->second);
    instance.enabled = true;
    bool active = entry->active;
    if (entry->geometry) {
      Visitor visitor = {&instance, &active, context->settings};
      BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(entry->geometry, &visitor);
    }
  }
  entry->geometry->methods->setState(entry->geometry, 0);
  BSGeometrySegmentData_EnableAllSegments(entry->geometry->methods->getData(entry->geometry));
  BSDismember_AttachSkinPart(entry->geometry, *context->destination);
  return 1;
}
}   // namespace ns_lambda_ee2718ad_operator_call

// @f4 0x1402b7380
namespace ns_lambda_5a24c1c7_operator_call {
// lambda_5a24c1c7_operator_call: 351 bytes.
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
    virtual int getKind();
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

struct Source
{
    uint8_t unk00[0x94];
    int32_t id;
};

struct Context
{
    Form** form;
    Source* source;
    uint32_t* skipIndex;
};

struct Ref
{
    Form* object;
};

uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* target, int32_t id);
bool BSGeometrySegmentData_GetSegmentEnabled(void* target, int32_t id, uint32_t index);
void BSGeometrySegmentData_DisableSegment(void* target, int32_t id, uint32_t index, uint32_t flags);
void BSGeometrySegmentData_UpdateDrawData(void* target);

int lambda_5a24c1c7_operator_call(Context* context, Ref* ref)
{
    if (ref->object->getKind() != 3)
        return 1;

    if (ref->object->match != *context->form)
        return 1;

    Form* node = ref->object->link;
    if (node->flag & 1)
    {
        (*context->form)->setFlag(true);
        return 1;
    }

    if (Form* child = node->getLinked())
    {
        void* first = child->getTarget();
        void* second = (*context->form)->getTarget();
        uint32_t count = BSGeometrySegmentData_GetSubSegmentCount(first, context->source->id);

        if (count != 0)
        {
            for (uint32_t i = 0; i < count; ++i)
            {
                if (*context->skipIndex == i || !BSGeometrySegmentData_GetSegmentEnabled(first, context->source->id, i))
                    BSGeometrySegmentData_DisableSegment(second, context->source->id, i, 0);
            }
        }
        else
        {
            if (!BSGeometrySegmentData_GetSegmentEnabled(first, context->source->id, 0xff))
                BSGeometrySegmentData_DisableSegment(second, context->source->id, 0xff, 0);
        }

        BSGeometrySegmentData_UpdateDrawData(second);
    }
    return 1;
}
}   // namespace ns_lambda_5a24c1c7_operator_call

// @f4 0x1402b7500
namespace ns_lambda_9a7bc4a3_operator_call {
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
    uint32_t       word60;      // 0x60
    uint32_t       word64;      // 0x64
    uint32_t       word68;      // 0x68
    uint32_t       word6C;      // 0x6C
    uint64_t       extra[18];   // 0x70..0xFF
    void*          guardPtr100; // 0x100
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
    TargetObj* obj;
};

struct TargetHolder // src: reasoned
{
    TargetContainer* container;
};

uint32_t CopySourceData( TargetHolder* holder, SourceData* dst ) // src: reasoned
{
    if ( dst->guardPtr100 == nullptr )
    {
        SourceData* src = holder->container->obj->vftable->GetData(
            holder->container->obj, &dst->header[2] );
        if ( src != nullptr )
        {
            dst->block30.CopyFrom( src->block30 );
            dst->block40.CopyFrom( src->block40 );
            uint32_t v50 = src->value50;
            float    x54 = src->vec54.x;
            float    y58 = src->vec54.y;
            float    z5c = src->vec54.z;
            dst->value50 = v50;
            dst->vec54.x = x54;
            dst->vec54.y = y58;
            dst->vec54.z = z5c;
            dst->word60  = src->word60;
            dst->word64  = src->word64;
            dst->word68  = src->word68;
            dst->word6C  = src->word6C;
        }
    }
    return 0;
}
}   // namespace ns_lambda_9a7bc4a3_operator_call

// @f4 0x1402b75d0
namespace ns_lambda_ff083842_operator_call {
extern "C" void* FixedStrings_strLimbNodeName;
extern "C" void BSGeometrySegmentData_DisableAllSegments(void* self);

extern "C" int lambda_ff083842_operator_call(void* self, void* obj)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10) == FixedStrings_strLimbNodeName) {
        return 2;
    }
    void** vtable = *reinterpret_cast<void***>(obj);
    void* r = reinterpret_cast<void*(*)(void*)>(vtable[0x40 / 8])(obj);
    if (r != nullptr) {
        void** vt2 = *reinterpret_cast<void***>(r);
        void* r2 = reinterpret_cast<void*(*)(void*)>(vt2[0x1d8 / 8])(r);
        if (r2 != nullptr) {
            BSGeometrySegmentData_DisableAllSegments(r2);
        }
    }
    return 0;
}
}   // namespace ns_lambda_ff083842_operator_call

// @f4 0x1402b7620
namespace ns_lambda_ff083842_helper_func_cdecl {
// lambda_ff083842_helper_func_cdecl: returns 2 when the object's name is the special name; otherwise refreshes the
// geometry of its 3D (slot 8, then slot 59) and returns 0.

struct GeometryData;

void BSGeometrySegmentData_DisableAllSegments(GeometryData* a_geometry);

class Loaded3D
{
public:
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
    virtual GeometryData* GetGeometry();
};

extern void* FixedStrings_strLimbNodeName;

class NamedObject3D
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual Loaded3D* Get3D();

    unsigned int lambda_ff083842_helper_func_cdecl();

    unsigned char pad08[0x8];
    void* name;
};

unsigned int NamedObject3D::lambda_ff083842_helper_func_cdecl()
{
    if (name == FixedStrings_strLimbNodeName) {
        return 2;
    }
    Loaded3D* loaded = Get3D();
    if (loaded) {
        GeometryData* geometry = loaded->GetGeometry();
        if (geometry) {
            BSGeometrySegmentData_DisableAllSegments(geometry);
        }
    }
    return 0;
}
}   // namespace ns_lambda_ff083842_helper_func_cdecl

// @f4 0x1402b7690
namespace ns_lambda_39606f33_operator_call {
uint64_t bhkNPCollisionObject_AccessBody(uint64_t);

uint32_t lambda_39606f33_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult1 = bhkNPCollisionObject_AccessBody(arg2);
        if (!(callResult1 == 0)) {
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x44);
            if (!((value2 & 0x1f00) != 0x100)) {
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint16_t value4 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x46);
                *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(value4);
                *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
                return 0;
            }
            *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_lambda_39606f33_operator_call

// @f4 0x1402b76f0
namespace ns_lambda_8108fa60_operator_call {
extern "C" void* bhkNPCollisionObject_AccessBody(void* self);

struct lambda_8108fa60_operator_call_Struct {
    uint32_t* unk00;
};

extern "C" int32_t lambda_8108fa60_operator_call(lambda_8108fa60_operator_call_Struct* self, void* param)
{
    if (param != nullptr) {
        void* result = bhkNPCollisionObject_AccessBody(param);
        if (result != nullptr) {
            uint32_t* ptr = self->unk00;
            uint16_t value = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(result) + 0x46);
            if (value != *ptr) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x40) &= 0xEFFFFFFF;
            }
        }
    }
    return 0;
}
}   // namespace ns_lambda_8108fa60_operator_call

// @f4 0x1402b7750
namespace ns_lambda_10018551_operator_call {
struct Candidate {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t kind;
};

struct Filter {
    uint32_t* wanted;
    uint32_t* source;
};

extern void* BSDismembermentLimbExtraData_sTag;
extern void* TaskQueueInterface_pInstance;
Candidate* NiObjectNET_GetExtraData(void* object, void* type);
void TaskQueueInterface_QueueBiped3DDetach(void* manager, uint32_t* id, void* object, uint32_t flag);

int32_t lambda_10018551_operator_call(Filter* self, void* object)
{
    if (object) {
        Candidate* c = NiObjectNET_GetExtraData(object, &BSDismembermentLimbExtraData_sTag);
        if (c) {
            uint32_t wanted = *self->wanted;
            if (c->id == wanted || wanted == (uint32_t)-1) {
                switch (c->kind) {
                case 1:
                case 3: {
                    uint32_t id = *self->source;
                    TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &id, object, 0);
                    break;
                }
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_lambda_10018551_operator_call

// @f4 0x1402b7830
namespace ns_lambda_4d194935_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4d194935_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_4d194935_operator_call

// @f4 0x1402b78b0
namespace ns_lambda_10cd3c53_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_10cd3c53_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_10cd3c53_operator_call

// @f4 0x1402b7940
namespace ns_lambda_92956685_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92956685_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_92956685_operator_call

// @f4 0x1402b7990
namespace ns_lambda_92956685_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92956685_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_92956685_helper_func_cdecl

// @f4 0x1402b7a10
namespace ns_lambda_8bb543cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_8bb543cd_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_8bb543cd_operator_call

// @f4 0x1402b7a30
namespace ns_lambda_8bb543cd_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_8bb543cd_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_8bb543cd_helper_func_cdecl

// @f4 0x1402b7ae0
namespace ns_lambda_8aad6262_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_lambda_8aad6262_operator_call

// @f4 0x1402b7b20
namespace ns_lambda_d97c9039_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_d97c9039_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_d97c9039_operator_call

// @f4 0x1402b7b40
namespace ns_lambda_fef31736_operator_call {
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
BSDismember::BSShaderDismembermentExtraData* lambda_fef31736_operator_call()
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
}   // namespace ns_lambda_fef31736_operator_call

// @f4 0x1402b7ba0
namespace ns_lambda_fef31736_helper_func_cdecl {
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
BSDismember::BSShaderDismembermentExtraData* lambda_fef31736_helper_func_cdecl()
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
}   // namespace ns_lambda_fef31736_helper_func_cdecl

// @f4 0x1402b7c10
namespace ns_lambda_d2df51ce_operator_call {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* lambda_d2df51ce_operator_call()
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
}   // namespace ns_lambda_d2df51ce_operator_call

// @f4 0x1402b7c70
namespace ns_lambda_d2df51ce_helper_func_cdecl {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* lambda_d2df51ce_helper_func_cdecl()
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
}   // namespace ns_lambda_d2df51ce_helper_func_cdecl

// @f4 0x1402b7d00
namespace ns_lambda_3859da8f_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_3859da8f_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_3859da8f_operator_call

// @f4 0x1402b7d50
namespace ns_BSTArray_Add_BSSubIndexTriShape {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSSubIndexTriShape(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSSubIndexTriShape

// @f4 0x1402b7dc0
namespace ns_BSTObjectArena_Add_NiAVObject {
extern "C" void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(void* self);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t count;
};

struct RefCounted {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_NiAVObject(Cls* self, RefCounted* item)
{
    RefCounted** slot = static_cast<RefCounted**>(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(self));
    if (slot != nullptr) {
        *slot = item;
        if (item != nullptr) {
            _InterlockedIncrement(&item->refCount);
        }
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject

// @f4 0x1402b7e10
namespace ns_BSTBTreePolicy_ClearEachImpl_BSDismember {
extern void BSTBTreePolicy_ClearNode_BSDismember(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSDismember(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSDismember(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSDismember

// @f4 0x1402b7e70
namespace ns_BSTBTreePolicy_ClearEachImpl_BSDismember_2 {
extern void BSTBTreePolicy_ClearNode_BSDismember_2(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSDismember_2(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSDismember_2(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSDismember_2

// @f4 0x1402b7ee0
namespace ns_BSTBTreePolicy_ClearNode_BSDismember {

// src: PC_PDB_2019 0x1402b7ee0

struct Node;
struct NoOpFunctor {};

struct Pool {
    uint8_t pad0[0x0C];
    uint32_t used_bytes_0x0c;
    uint8_t pad10[0x08];
    Node* free_head_0x18;

    void BSTBTreePolicy_ClearNode_BSDismember(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

struct Node {
    NiRefObject* entries_0x00[6];
    Node* children_0x30[7];
    uint32_t count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

void Pool::BSTBTreePolicy_ClearNode_BSDismember(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory) {
    Node* node = *appNode;
    if (node != nullptr) {
        unsigned int count = node->count_0x68;
        if (count != 0) {
            Node** cursor = node->children_0x30;
            long long offset = (long long)(char*)node - (long long)(char*)cursor;
            do {
                BSTBTreePolicy_ClearNode_BSDismember(cursor, arFunctor, abFreeMemory);
                NiRefObject* object = *(NiRefObject**)((char*)cursor + offset);
                if (object != nullptr) {
                    object->DecRefCount();
                }
                ++cursor;
            } while (--count != 0);
            BSTBTreePolicy_ClearNode_BSDismember(cursor, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            used_bytes_0x0c -= 6;
            *appNode = nullptr;
            return;
        }
        node->children_0x30[0] = free_head_0x18;
        node->count_0x68 = 0;
        free_head_0x18 = node;
        *appNode = nullptr;
        return;
    }
    *appNode = nullptr;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSDismember

// @f4 0x1402b7fe0
namespace ns_BSTBTreePolicy_ClearNode_BSDismember_2 {
// BSTBTreePolicy_ClearNode_BSDismember_2: empties a subtree of a block-based map: for a node with keys, every child subtree is emptied first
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

struct MapNode
{
    BSFixedString keys[6];
    MapNode* children[7];
    uint32_t count;
    uint8_t unknown06c[0x4];
};

struct BlockMap
{
    void BSTBTreePolicy_ClearNode_BSDismember_2(MapNode*& link, uint32_t* scratch, bool release);
    void BSTObjectArenaScrapAlloc_Deallocate(MapNode* node);   // gives a node back

    uint8_t unknown000[0xc];
    int32_t units;
    MapNode* root;
    MapNode* spare;
};

void BlockMap::BSTBTreePolicy_ClearNode_BSDismember_2(MapNode*& link, uint32_t* scratch, bool release)
{
    MapNode* node = link;
    if (node)
    {
        uint32_t count = node->count;
        if (count)
        {
            MapNode** child = node->children;
            BSFixedString* key = node->keys;
            do
            {
                BSTBTreePolicy_ClearNode_BSDismember_2(*child, scratch, release);
                key->~BSFixedString();
                ++child;
                ++key;
            } while (--count);
            BSTBTreePolicy_ClearNode_BSDismember_2(*child, scratch, release);
        }
        if (release)
        {
            BSTObjectArenaScrapAlloc_Deallocate(node);
            units -= 6;
        }
        else
        {
            node->children[0] = spare;
            node->count = 0;
            spare = node;
        }
    }
    link = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSDismember_2

// @f4 0x1402b90b0
namespace ns_NiNode_ForEachChild_lambda_ec2ceb63 {
class BSFixedString;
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
    char cUnk10[0x8];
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

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;                  // 0x08
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

extern const BSFixedString BSDismembermentLimbExtraData_sTag;

struct DismemberTarget
{
    char cUnk00[0x8c];
    unsigned int uiUnk8C;  // 0x8C
};

// The BSDismember.cpp lambda: finds the child node tagged with the request's id.
struct lambda_ec2ceb6391c7248898396184d2381c55
{
    NiPointer<NiNode>& rspNode;           // 0x00 (captured by reference)
    const DismemberTarget* pRequest;  // 0x08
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
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pChild = m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
        {
            NiExtraData* pExtra = pChild->GetExtraData(BSDismembermentLimbExtraData_sTag);
            if (pExtra && pExtra->uiUnk18 == aFunctor.pRequest->uiUnk8C)
            {
                aFunctor.rspNode = pChild->IsNode();
                eResult = BSContainer::Stop;
            }
            else
                eResult = BSContainer::Continue;
        }
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ec2ceb63

// @f4 0x1402b9180
namespace ns_ProcessLists_ForEachGlobalEffect_lambda_5a24c1c7 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_ForEach_lambda_5a24c1c7(void* sub, void* arg);
}

struct _1402b9180_AutoLock {
    BSSpinLock* lock;
    _1402b9180_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_1402b9180_AutoLock() {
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

struct _LockedUpdater_1402b9180 {
    uint8_t pad00[0xf8];
    uint8_t sub[0x18];
    BSSpinLock lock;

    void UpdateMember(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_ForEach_lambda_5a24c1c7.
// src: reasoned name
void _LockedUpdater_1402b9180::UpdateMember(void* arg) {
    _1402b9180_AutoLock guard(&lock);
    BSTArray_ForEach_lambda_5a24c1c7(sub, arg);
}
}   // namespace ns_ProcessLists_ForEachGlobalEffect_lambda_5a24c1c7

// @f4 0x1402b9200
namespace ns_BSTScatterTableKernel_GetAt_BSDismember {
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
bool BSTScatterTableKernel_GetAt_BSDismember(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSDismember

// @f4 0x1402b9270
namespace ns_BSTScatterTableKernel_GetAt_BSDismember_2 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_BSDismember_2(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSDismember_2

// @f4 0x1402b9390
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d9a62709 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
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

struct Registry
{
    Object** items;       // 0x00
    char pad08[0x18 - 0x8];
    BSReadWriteLock lock;           // 0x18

    Object* NiExtraDataContainer_GetOrCreate_lambda_d9a62709(const void* key, void* source);
};

int NiExtraDataContainer_FindIndex(Registry* self, const void* key) throw();
Object* lambda_d9a62709_operator_call(void* source) throw();
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(Registry* self, Object* object) throw();
void NiExtraDataContainer_CheckLargeSize(Registry* self) throw();

Object* Registry::NiExtraDataContainer_GetOrCreate_lambda_d9a62709(const void* key, void* source)
{
    BSAutoWriteLock guard(&lock);
    Object* result;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0)
    {
        result = items[(uint32_t)index];
    }
    else
    {
        result = lambda_d9a62709_operator_call(source);
        if (result)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d9a62709

// @f4 0x1402b94e0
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
extern "C" __declspec(thread) uint32_t etMemContextS_2;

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
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }
    ~AutoTag() {
        etMemContextS_2 = prev;
    }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d2df51ce(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce

// @f4 0x1402b9620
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

extern "C" __declspec(thread) uint32_t etMemContextS_2;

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
    AutoTag(uint32_t v) { prev = etMemContextS_2; etMemContextS_2 = v; }
    ~AutoTag() { etMemContextS_2 = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d9a62709(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d9a62709

// @f4 0x1402b9760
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
extern "C" __declspec(thread) uint32_t etMemContextS_2;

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
    AutoTag(uint32_t v) { prev = etMemContextS_2; etMemContextS_2 = v; }
    ~AutoTag() { etMemContextS_2 = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_fef31736(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_fef31736

// @f4 0x1402b98a0
namespace ns_NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData {
extern uint8_t BSDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(uint64_t argument1)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(argument1, (uint64_t)BSDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData

// @f4 0x1402b98c0
namespace ns_NiObjectNET_GetOrCreateExtraDataType {
extern uint8_t BSDismember_BSShaderDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_lambda_fef31736(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType(uint64_t argument1)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_lambda_fef31736(argument1, (uint64_t)BSDismember_BSShaderDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraDataType

// @f4 0x1402ba1e0
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSDismember_3(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSDismember(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSDismember_3(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember

// @f4 0x1402ba280
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember_2 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSDismember_4(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSDismember_2(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSDismember_4(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember_2

// @f4 0x1402ba320
namespace ns_BSTScatterTableBase_KillTable_BSDismember {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSDismember(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSDismember

// @f4 0x1402ba3e0
namespace ns_BSTScatterTableBase_KillTable_lambda_2c9595df_bool {
struct OwnedObject;
struct PoolEntryObject;
struct VisitOwner;

void FinalizeDismembermentForActor_BSDismember(uint32_t* key, VisitOwner* owner);
void FinalizeDismembermentData_dtor(PoolEntryObject* object);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolEntry {
    uint32_t key;
    uint32_t unk04;
    PoolEntryObject* object;
    int64_t handle;
};

struct PoolTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry* entries;
};

int BSTScatterTableBase_KillTable_lambda_2c9595df_bool(PoolTable* self, void* unused, bool freeAll)
{
    PoolEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->handle != 0)
            {
                PoolEntryObject* object = entry->object;
                uint32_t key = entry->key;
                FinalizeDismembermentForActor_BSDismember(&key, (VisitOwner*)object);
                if (object != nullptr)
                {
                    FinalizeDismembermentData_dtor(object);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
                }
                entry->handle = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_2c9595df_bool

// @f4 0x1402ba4f0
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

bool BSTBTreePolicy_Search_BSDismember(Node* node, const uint64_t& key)
{
    do
    {
        uint32_t count = node->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = BSFixedString_QString(key);
            if (keyHash <= BSFixedString_QString(node->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && node->keys[hi] == key)
            return true;
        node = node->children[hi];
    } while (node);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSDismember

// @f4 0x1402ba5b0
namespace ns_BSTScatterTableKernel_SetAt_BSDismember {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSDismember(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSDismember(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDismember

// @f4 0x1402ba720
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember {
void BSTBTreePolicy_InsertEntryAtRoot_BSDismember_2(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSDismember_2(first, second, third, fourth, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember

// @f4 0x1402ba740
namespace ns_BSTBTreePolicy_SetAtImpl_BSDismember {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSDismember(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BSDismember(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSDismember(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSDismember

// @f4 0x1402ba760
namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSDismember(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSDismember(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSDismember(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSDismember(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSDismember(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember

// @f4 0x1402ba7f0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_ab6f60cb_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_ab6f60cb_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb

// @f4 0x1402ba8c0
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
struct NiChildPointer
{
    NiAVObject* m_pObject;
};

// NiTObjectArray<NiPointer<NiAVObject> >  // src: PDB 1.10.155
struct NiChildArray
{
    void* vftable;                    // 0x00
    NiChildPointer* m_pBase;          // 0x08
    unsigned short m_usMaxSize;       // 0x10
    unsigned short m_usSize;          // 0x12
};

// NiNode  // src: PDB 1.10.155
struct NiNode
{
    void* vftable;
    char pad0[0x118];
    NiChildArray m_kChildren;   // 0x120
};

// BSGeometry  // src: PDB 1.10.155
struct BSGeometry
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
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
    BSVisit::BSVisitControl eResult = BSVisit::BSVC_Continue;
    if (apAVObject != nullptr && apAVObject->m_kName.pData != FixedStrings_strLimbNodeName.pData) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry != nullptr) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData != nullptr)
                BSGeometrySegmentData_DisableAllSegments(pSegmentData);
        }

        NiNode* pNode = apAVObject->IsNode_2();
        if (pNode != nullptr) {
            unsigned int uiChildCount = pNode->m_kChildren.m_usSize;
            for (unsigned int uiIndex = 0; uiIndex < uiChildCount; ++uiIndex) {
                if (eResult == BSVisit::BSVC_Abort)
                    break;
                NiChildPointer* pChildren = pNode->m_kChildren.m_pBase;
                NiAVObject* pChild = pChildren[uiIndex].m_pObject;
                eResult = BSVisit_TraverseScenegraphAVObjects_lambda_ff083842(pChild, visitor);
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff083842

// @f4 0x1402ba9b0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_10018551 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_10018551_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_10018551(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_10018551_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_10018551(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_10018551

// @f4 0x1402baa70
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_4d6011ae_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_4d6011ae_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae

// @f4 0x1402bab30
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aac01282 {
struct Node;
struct Leaf;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf* unk40();
};

struct Leaf {
    uint8_t field00[0x108];
    uint64_t flags;
};

struct Node {
    uint8_t field00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphGeometries_lambda_aac01282(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->unk40()) {
            leaf->flags |= 0x100000;
        } else if (Node* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_aac01282(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aac01282

// @f4 0x1402babf0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_c4d368fb_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_c4d368fb_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb

// @f4 0x1402bacb0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_d62e5c9d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_d62e5c9d_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d

// @f4 0x1402bad70
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_d67a0c70_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_d67a0c70_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70

// @f4 0x1402bae30
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_a2c6cc6d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_a2c6cc6d_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d

// @f4 0x1402baef0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e74b430e {
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiRTTI;

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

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
class NiAVObject : public NiObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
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
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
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
    BSVisitControl eControl = BS_VISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry) {
            eControl = visitor(pGeometry);
        } else {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode) {
                const unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eControl != BS_VISIT_STOP; ++i) {
                    eControl = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
    }
    return eControl;
}

} // namespace BSVisit
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e74b430e

// @f4 0x1402bafc0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_ecf340cc_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_ecf340cc_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc

// @f4 0x1402bb080
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40 {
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

int lambda_0f436a40_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_0f436a40_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40

// @f4 0x1402bb160
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_39606f33 {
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

int lambda_39606f33_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_39606f33_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_39606f33

// @f4 0x1402bb240
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a {
class NiNode;

class NiCollisionObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetWorldObject();
};

// The functor run on every collision object of the tree.
struct CollisionVisitor {
    int lambda_96b1420a_operator_call(NiCollisionObject* collision);
};

enum VisitControl {
    kVisitContinue,
    kVisitStop,
    kVisitSkipChildren
};

class NiAVObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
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
int BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(NiAVObject* object, CollisionVisitor& visitor) {
    int result = kVisitContinue;
    if (object) {
        NiCollisionObject* collision = object->GetCollisionObject();
        if (collision && collision->GetWorldObject())
            result = visitor.lambda_96b1420a_operator_call(collision);
        if (result == kVisitSkipChildren)
            result = kVisitContinue;
        else {
            NiNode* node = object->IsNode();
            if (node) {
                uint32_t count = node->GetChildren().size;
                for (uint32_t i = 0; i < count && result != kVisitStop; ++i)
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(node->GetChildren().GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a

// @f4 0x1402bb320
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60 {
struct CollisionBody
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t flags;
    uint16_t unk44;
    uint16_t layer;
};

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void* GetBody();
};

CollisionBody* bhkNPCollisionObject_AccessBody(NiCollisionObject* object);

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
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
    uint32_t* layer;
};

// Clears flag 0x10000000 on every body in the tree whose layer differs from the visitor's; returns 1 to stop.
int BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(NiAVObject* object, LayerVisitor* visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (object)
    {
        NiCollisionObject* collision = object->GetCollisionObject();
        if (collision && collision->GetBody())
        {
            CollisionBody* body = bhkNPCollisionObject_AccessBody(collision);
            if (body && body->layer != *visitor->layer)
                body->flags &= ~0x10000000u;
        }
        NiNode* node = object->IsNode();
        if (node)
        {
            uint32_t count = node->GetChildCount();
            for (; i < count; ++i)
            {
                if (result == 1)
                    break;
                NiAVObject* child = node->GetChildren()[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60

// @f4 0x1402bb400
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

int lambda_452de65a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_452de65a(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_452de65a_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_452de65a(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_452de65a

// @f4 0x1402bb4e0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3 {
// BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3: walks a scene graph depth first. Each node is handed to lambda_9a7bc4a3_operator_call with the visitor; its result 0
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
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_9a7bc4a3_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_9a7bc4a3_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3

// @f4 0x1402bb5a0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37 {
// BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37: walks a scene graph depth first. Each node is handed to lambda_9eb2dc37_operator_call with the visitor; its result 0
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
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_9eb2dc37_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_9eb2dc37_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37

// @f4 0x1402bb7a0
namespace ns_BSScrapArray_NiNode_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiNode_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiNode_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiNode_ctor

// @f4 0x1402bb7d0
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

// @f4 0x1402bb7f0
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiNode_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiNode_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_ctor

// @f4 0x1402bb820
namespace ns_BSTArray_ctor_BSDismember {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0xc0);
    return fields;
}
}   // namespace ns_BSTArray_ctor_BSDismember

// @f4 0x1402bb880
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

// @f4 0x1402bb930
namespace ns_BSTBTree_ctor_BSDismember {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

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

// @f4 0x1402bb980
namespace ns_BSTBTree_ctor_BSDismember_2 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSDismember_2(BlockTree* tree)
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
}   // namespace ns_BSTBTree_ctor_BSDismember_2

// @f4 0x1402bb9d0
namespace ns_BSTBTreePolicy_ctor_BSDismember {
struct ScratchAllocator
{
    void* heap;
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
    uint32_t count;
    uint32_t capacity;
    ScratchBlock* first;
    ScratchBlock* current;

    ScratchBuffer();
    ScratchBuffer* BSTBTreePolicy_ctor_BSDismember();
};

inline ScratchBuffer::ScratchBuffer()
{
    BSTObjectArenaScrapAllocBase_ctor(&allocator);
    capacity = 6;
    count = 0;
    first = 0;
    current = 0;
    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(&allocator, 0x80);
    block->UsedCount() = 0;
    block->Next() = 0;
    first = block;
}

ScratchBuffer* ScratchBuffer::BSTBTreePolicy_ctor_BSDismember()
{
    this->ScratchBuffer::ScratchBuffer();
    return this;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSDismember

// @f4 0x1402bba20
namespace ns_BSTBTreePolicy_ctor_BSDismember_2 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSDismember_2(BlockTree* tree)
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
}   // namespace ns_BSTBTreePolicy_ctor_BSDismember_2

// @f4 0x1402bbad0
namespace ns_BSTHashMapBase_ctor_BSDismember {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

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

// @f4 0x1402bbb20
namespace ns_BSTHashMapBase_ctor_BSDismember_2 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSDismember_2(BlockTree* tree)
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
}   // namespace ns_BSTHashMapBase_ctor_BSDismember_2

// @f4 0x1402bbbf0
namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_ctor {
uint64_t BSTPoint3_float_BSTPointDefaultOps_float_ctor(uint64_t value)
{
    return value;
}
}   // namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_ctor

// @f4 0x1402bbc00
namespace ns_BSTPoint3Base_float_ctor_float_float_float {
struct S { float a; float b; float c; };
S* BSTPoint3Base_float_ctor_float_float_float(S* self, float x, float y, float z)
{
    self->a = x;
    self->b = y;
    self->c = z;
    return self;
}
}   // namespace ns_BSTPoint3Base_float_ctor_float_float_float

// @f4 0x1402bbc20
namespace ns_BSTPoint3Base_float_ctor_void {
// Returns the object itself.
void* BSTPoint3Base_float_ctor_void(void* self) { return self; }
}   // namespace ns_BSTPoint3Base_float_ctor_void

// @f4 0x1402bbc30
namespace ns_BSTScatterTable_ctor_BSDismember {
struct TableSentinel;
// The marker that ends every chain of an empty table.
extern const TableSentinel BSTScatterTableKernel_deadbeef_60;

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    ScatterTableState* BSTScatterTable_ctor_BSDismember();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    const TableSentinel* sentinel;
    uint64_t unk18;
    void* entries;
};

// Sets the table up empty and returns it.
ScatterTableState* ScatterTableState::BSTScatterTable_ctor_BSDismember()
{
    capacity = 0;
    free = 0;
    good = 0;
    sentinel = &BSTScatterTableKernel_deadbeef_60;
    entries = 0;
    return this;
}
}   // namespace ns_BSTScatterTable_ctor_BSDismember

// @f4 0x1402bbc50
namespace ns_BSTScatterTableBase_ctor_BSDismember {
extern uint8_t BSTScatterTableKernel_deadbeef_60;
// src: reasoned — initializes empty string-buffer storage and its default data
// pointer.
void *InitializeDefaultStringBuffer(void *buffer) {
  uint8_t *data = static_cast<uint8_t *>(buffer);
  *reinterpret_cast<uint64_t *>(data + 4) = 0;
  *reinterpret_cast<uint32_t *>(data + 0xC) = 0;
  *reinterpret_cast<void **>(data + 0x10) = &BSTScatterTableKernel_deadbeef_60;
  *reinterpret_cast<uint64_t *>(data + 0x20) = 0;
  return buffer;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSDismember

// @f4 0x1402bbc70
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSDismember {
// src: REASONED initializes two fields from separate caller-provided inputs.
uint8_t* CopyInputsToDwordAt0AndQwordAt8(uint8_t* fields, const uint32_t* first, const uint64_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    *reinterpret_cast<uint64_t*>(fields + 8) = second[0];
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSDismember

// @f4 0x1402bbc80
namespace ns_BSTScatterTableEntry_ctor_BSDismember {
// src: REASONED initializes one value field and the fields supplied through both input pointers.
uint8_t* InitializeThreeInputsAt0And10And8(uint8_t* fields, uintptr_t value, const uint32_t* first, const uintptr_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    const uintptr_t extra = second[0];
    *reinterpret_cast<uint64_t*>(fields + 16) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = extra;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSDismember

// @f4 0x1402bbca0
namespace ns_BSTScatterTableHeapAllocator_ctor {
// Returns the object itself.
void* BSTScatterTableHeapAllocator_ctor(void* self) { return self; }
}   // namespace ns_BSTScatterTableHeapAllocator_ctor

// @f4 0x1402bbcb0
namespace ns_BSTScatterTableKernel_ctor_BSDismember {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x4];
	unsigned __int64 u4;
	unsigned int uc;
	void** pVtable10;
};
#pragma pack(pop)
extern void* BSTScatterTableKernel_deadbeef_60[];

Object* BSTScatterTableKernel_ctor_BSDismember(Object* apThis)
{
	apThis->u4 = 0;
	apThis->uc = 0;
	apThis->pVtable10 = BSTScatterTableKernel_deadbeef_60;
	return apThis;
}
}   // namespace ns_BSTScatterTableKernel_ctor_BSDismember

// @f4 0x1402bbcd0
namespace ns_BSTScrapSet_NiPointer_bhkNPCollisionObject_ctor {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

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

// @f4 0x1402bbe30
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSDismember {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSDismember();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSDismember()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSDismember

// @f4 0x1402bbe70
namespace ns_BSTAlignedHeapArrayAllocator_Allocator_ctor {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedHeapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedHeapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_Allocator_ctor

// @f4 0x1402bbec0
namespace ns_BSDismembermentExtraData_ctor {
uint64_t NiExtraData_ctor_void();
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t NiExtraData_SetName(uint64_t, uint64_t);

extern unsigned char BSDismembermentExtraData_vftable[];
extern unsigned char BSDismembermentExtraData_sTag[];

uint64_t BSDismembermentExtraData_ctor(uint64_t arg1)
{
    NiExtraData_ctor_void();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSDismembermentExtraData_vftable);
    uint64_t loopValue1 = arg1 + 0x18;
    uint32_t loopValue2 = 15;
    do {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    NiExtraData_SetName(arg1, reinterpret_cast<uintptr_t>(BSDismembermentExtraData_sTag));
    return arg1;
}
}   // namespace ns_BSDismembermentExtraData_ctor

// @f4 0x1402bbf30
namespace ns_BSShaderMaterialExtraData_ctor {
struct StringPoolEntry;

struct BSFixedString {
    StringPoolEntry* entry;
};

struct NiExtraData {
    const void* dispatch;
    uint32_t refCount;
    BSFixedString name;
};

struct BSShaderMaterialExtraData : NiExtraData {
    void* material;
};

extern const void* const BSShaderMaterialExtraData_vftable[];
extern BSFixedString BSShaderMaterialExtraData_TagS;
NiExtraData* NiExtraData_ctor_void(NiExtraData* data);
void NiExtraData_SetName(NiExtraData* data, const BSFixedString& name);

// RTTI: BSShaderMaterialExtraData.
extern "C" BSShaderMaterialExtraData* BSShaderMaterialExtraData_ctor(BSShaderMaterialExtraData* data, void* material)
{
    NiExtraData_ctor_void(data);
    data->dispatch = BSShaderMaterialExtraData_vftable;
    data->material = material;
    NiExtraData_SetName(data, BSShaderMaterialExtraData_TagS);
    return data;
}
}   // namespace ns_BSShaderMaterialExtraData_ctor

// @f4 0x1402bbf90
namespace ns_BSDismember_BoneMapEntry_ctor_BSDismember_BoneMapEntry {
void BSFixedString_ctor_BSFixedString(void* apThis);

void* BSDismember_BoneMapEntry_ctor_BSDismember_BoneMapEntry(void* apThis)
{
	BSFixedString_ctor_BSFixedString(apThis);
	return apThis;
}
}   // namespace ns_BSDismember_BoneMapEntry_ctor_BSDismember_BoneMapEntry

// @f4 0x1402bbfb0
namespace ns_BSDismember_BoneMapEntry_ctor_void {
void BSFixedString_ctor_char(void*, int);

void* BSDismember_BoneMapEntry_ctor_void(void* apArg1)
{
    BSFixedString_ctor_char(apArg1, 0);
    return apArg1;
}
}   // namespace ns_BSDismember_BoneMapEntry_ctor_void

// @f4 0x1402bd0f0
namespace ns_BSDismember_SeveredLimbData_dtor {
// A reference-counted object that deletes itself through its second virtual function.
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis();

    long refCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer {
    ~RefPointer();

    RefObject* object;
};

RefPointer::~RefPointer()
{
    RefObject* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->DeleteThis();
}
}   // namespace ns_BSDismember_SeveredLimbData_dtor

// @f4 0x1402bd110
namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_operator_assign {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* BSTPoint3_float_BSTPointDefaultOps_float_operator_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_operator_assign

// @f4 0x1402bd130
namespace ns_BSTPoint3Base_float_operator_assign {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* BSTPoint3Base_float_operator_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace ns_BSTPoint3Base_float_operator_assign

// @f4 0x1402bd150
namespace ns_NiPointer_BSShaderTextureSet_operator_assign_NiPointer_BSShaderTextureSet {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSShaderTextureSet_operator_assign_NiPointer_BSShaderTextureSet(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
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
}   // namespace ns_NiPointer_BSShaderTextureSet_operator_assign_NiPointer_BSShaderTextureSet

// @f4 0x1402bd190
namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_NiPointer_BSSubIndexTriShape {
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long referenceCount;
};

struct ObjectPtr {
    RefCountedObject* pointer;

    ObjectPtr& NiPointer_BSSubIndexTriShape_operator_assign_NiPointer_BSSubIndexTriShape(const ObjectPtr& source);
};

ObjectPtr& ObjectPtr::NiPointer_BSSubIndexTriShape_operator_assign_NiPointer_BSSubIndexTriShape(const ObjectPtr& source)
{
    RefCountedObject* replacement = source.pointer;
    RefCountedObject* previous = pointer;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        pointer = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_NiPointer_BSSubIndexTriShape

// @f4 0x1402bd1d0
namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_BSSubIndexTriShape {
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
RefCell42a* NiPointer_BSSubIndexTriShape_operator_assign_BSSubIndexTriShape(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_BSSubIndexTriShape

// @f4 0x1402bd210
namespace ns_NiPointer_bhkNPCollisionObject_operator_assign_NiPointer_bhkNPCollisionObject {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_bhkNPCollisionObject_operator_assign_NiPointer_bhkNPCollisionObject(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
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
}   // namespace ns_NiPointer_bhkNPCollisionObject_operator_assign_NiPointer_bhkNPCollisionObject

// @f4 0x1402bd270
namespace ns_BSDismember_BoneMapEntry_operator_assign {
void BSFixedString_operator_assign_BSFixedString(void* apThis);

void* BSDismember_BoneMapEntry_operator_assign(void* apThis)
{
	BSFixedString_operator_assign_BSFixedString(apThis);
	return apThis;
}
}   // namespace ns_BSDismember_BoneMapEntry_operator_assign

// @f4 0x1402bd290
namespace ns_BSTScrapSet_Entry_operator_assign_BSTScrapSet_NiPointer_bhkNPCollisionObject_Entry {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** BSTScrapSet_Entry_operator_assign_BSTScrapSet_NiPointer_bhkNPCollisionObject_Entry(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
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
}   // namespace ns_BSTScrapSet_Entry_operator_assign_BSTScrapSet_NiPointer_bhkNPCollisionObject_Entry

// @f4 0x1402bd2d0
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSDismember {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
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
// A reference-counted pointer and a pointer-sized value; BSTBTreePolicy_EntryAccum_operator_assign_BSDismember is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuebd2d0
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08

	PointerWithValuebd2d0& BSTBTreePolicy_EntryAccum_operator_assign_BSDismember(const PointerWithValuebd2d0& a_source);
};

PointerWithValuebd2d0& PointerWithValuebd2d0::BSTBTreePolicy_EntryAccum_operator_assign_BSDismember(const PointerWithValuebd2d0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSDismember

// @f4 0x1402bd320
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSDismember_2 {
void BSFixedString_operator_assign_BSFixedString(void*);
void* BSTBTreePolicy_EntryAccum_operator_assign_BSDismember_2(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign_BSFixedString(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSDismember_2

// @f4 0x1402bd440
namespace ns_NiPointer_BSGeometrySegmentData_operator_cast_BSGeometrySegmentData {
uint64_t NiPointer_BSGeometrySegmentData_operator_cast_BSGeometrySegmentData(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace ns_NiPointer_BSGeometrySegmentData_operator_cast_BSGeometrySegmentData

// @f4 0x1402bd450
namespace ns_NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet

// @f4 0x1402bd460
namespace ns_BSTSmartPointer_operator_arrow_BSDismember {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_BSDismember(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_BSDismember

// @f4 0x1402bd470
namespace ns_BSTObjectArena_Iterator_operator_arrow_BSDismember {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_operator_arrow_BSDismember(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_BSDismember

// @f4 0x1402bd480
namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul

// @f4 0x1402bd490
namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_DismemberCSData_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_mul

// @f4 0x1402bd4a0
namespace ns_BSTArrayIterator_NiNode_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_NiNode_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_NiNode_operator_mul

// @f4 0x1402bd4b0
namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul

// @f4 0x1402bd4c0
namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul

// @f4 0x1402bd4d0
namespace ns_BSTObjectArena_Iterator_operator_mul_BSDismember {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_operator_mul_BSDismember(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BSDismember

// @f4 0x1402bd4e0
namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc

// @f4 0x1402bd4f0
namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSDismember_DismemberCSData_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_inc

// @f4 0x1402bd500
namespace ns_BSTArrayIterator_NiNode_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_NiNode_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiNode_operator_inc

// @f4 0x1402bd510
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

// @f4 0x1402bd520
namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc

// @f4 0x1402bd530
namespace ns_BSTObjectArena_Iterator_operator_inc_BSDismember {
// One block of a block chain; the next block follows the fixed-size payload.
// src: reasoned name (0x380-byte payload and a next link, as in BlockChain)
struct ChainBlock
{
    char payload[0x380];   // 0x000
    ChainBlock* next;      // 0x380
};

// A walk position: the current element and the block that holds it.
// src: reasoned name (BlockChain iterator)
struct ChainCursor
{
    char* pos;             // 0x00
    ChainBlock* block;     // 0x08
};

// Steps the cursor one element (0x38 bytes) forward, moving to the next block
// when the current one is exhausted.  src: reasoned name
ChainCursor* Advance(ChainCursor* cursor)
{
    ChainBlock* block = cursor->block;
    cursor->pos += 0x38;
    if (cursor->pos >= (char*)&block->next)
    {
        cursor->block = block->next;
        if (cursor->block != 0)
            cursor->pos = (char*)cursor->block;
    }
    return cursor;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BSDismember

// @f4 0x1402bd560
namespace ns_BSTObjectArena_Iterator_operator_inc_BSDismember_2 {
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
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BSDismember_2

// @f4 0x1402bd590
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSDismember {
// Reasoned: a writer that stores a value through the pointer it holds (a visitor callback; always continues).
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSDismember_Writer
{
    void** target;
    bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSDismember(void* unused, void* const* value);
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSDismember_Writer::BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSDismember(void* unused, void* const* value)
{
    *target = *value;
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSDismember

// @f4 0x1402bd5a0
namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_BSDismember {
// Always reports the same state value.
int BSTBTreePolicy_NoOpFunctor_operator_call_BSDismember()
{
    return 1;
}
}   // namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_BSDismember

// @f4 0x1402bd5b0
namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_u_int {
// BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_u_int: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_u_int(void* self) { return 1; }
}   // namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_u_int

// @f4 0x1402bd5c0
namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_u_int {
// Does nothing (an empty override or callback).
void BSTBTreePolicy_NoOpFunctor_operator_call_u_int()
{
}
}   // namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_u_int

// @f4 0x1402bd5d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSDismember {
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
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSDismember(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSDismember(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSDismember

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
    long refCount;
};
#endif

NiRefObject** BSTTuple_NiPointer_NiAVObject_bool_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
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

struct PolymorphicObject {
    void* vtable;
};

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
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSShaderMaterialExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiExtraData_dtor(void*);

void* BSShaderMaterialExtraData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSShaderMaterialExtraData_vftable;
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
    }
    apArg1->m18 = 0;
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

uint8_t* BSDismember_DismemberCSData_scalar_deleting_dtor(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x1f0);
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
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSDismember {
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

NiRefObject** BSTScrapSet_Entry_scalar_deleting_dtor_BSDismember(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSDismember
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
    long refCount;
};
#endif

NiRefObject** BSDismember_SeveredLimbData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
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
}   // namespace ns_BSDismember_SeveredLimbData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bda90
namespace ns_VATSCommand_scalar_deleting_dtor {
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
}   // namespace ns_VATSCommand_scalar_deleting_dtor

// @f4 0x1402bdb00
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add {
struct Form;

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

struct FormArray : BSTArrayHeapAllocator
{
    uint32_t size;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add(FormArray* array, Form* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(*array);
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->capacity, sizeof(Form*));
    if (index != uint32_t(-1))
    {
        Form** slot = array->entries + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add

// @f4 0x1402bdb60
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_NiNode_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Add

// @f4 0x1402bdbc0
namespace ns_BSTArray_Add_BSDismember_SeveredLimbData {
extern void BSTArray_ConstructItems_u_int_u_int_BSDismember_SeveredLimbData(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSizeC0(uint8_t* fields, const void* value) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_u_int_u_int_BSDismember_SeveredLimbData(fields, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSDismember_SeveredLimbData

// @f4 0x1402bdc30
namespace ns_BSTObjectArena_Add_BSTTuple_NiPointer_NiAVObject_bool {
struct RefHolder {
    void* ptr;
    uint8_t flag;
};

struct RefSource {
    void* ptr;
    uint8_t flag;
};

struct RefCounted {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t refCount;
};

struct RefContainer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;
};

RefHolder* BSTObjectArena_Reserve_BSDismember(RefContainer* container);

uint32_t BSTObjectArena_Add_BSTTuple_NiPointer_NiAVObject_bool(RefContainer* container, RefSource* source)
{
    RefHolder* holder = BSTObjectArena_Reserve_BSDismember(container);
    if (holder) {
        holder->ptr = source->ptr;
        RefCounted* counted = (RefCounted*)source->ptr;
        if (counted)
            _InterlockedIncrement((long*)&counted->unk08);
        holder->ptr = counted;
        holder->flag = source->flag;
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_NiPointer_NiAVObject_bool

// @f4 0x1402bdc80
#pragma push_macro("BSTObjectArenaHeapAlloc_1402bdc80")
#pragma push_macro("BSTObjectArena_1402bdc80")
#pragma push_macro("HavokBodySaveLoad_1402bdc80")
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add {
// addr: 0x1402bdc80
// src: public symbol PC_PDB_2019 0x1402bdc80
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Add
// Shared/TempEffects/BSDismember.cpp
// Reserves a slot in the arena, copy-constructs the element into it and
// returns the index of the new element.

struct NiPoint3
{
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08

    NiPoint3(const NiPoint3& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

struct NiQuaternion
{
    float w;    // +0x00
    float x;    // +0x04
    float y;    // +0x08
    float z;    // +0x0C

    NiQuaternion(const NiQuaternion& arOther)
        : w(arOther.w), x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

#define HavokBodySaveLoad_1402bdc80 HavokBodySaveLoad
struct HavokBodySaveLoad_1402bdc80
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

#define BSTObjectArenaHeapAlloc_1402bdc80 BSTObjectArenaHeapAlloc
struct BSTObjectArenaHeapAlloc_1402bdc80
{
};

#define BSTObjectArena_1402bdc80 BSTObjectArena
template <class T, class Alloc, int PageSize>
class BSTObjectArena_1402bdc80
{
    friend unsigned int BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add(BSTObjectArena_1402bdc80<HavokBodySaveLoad_1402bdc80, BSTObjectArenaHeapAlloc_1402bdc80, 16>* apThis, const HavokBodySaveLoad_1402bdc80& arElem);

private:
    void* Reserve();

    char pad00[0x20];       // +0x00
    char* pCurrAddPos;      // +0x20
    char* pCurrHeadPos;     // +0x28
    unsigned int Size;      // +0x30
};

typedef BSTObjectArena_1402bdc80<HavokBodySaveLoad_1402bdc80, BSTObjectArenaHeapAlloc_1402bdc80, 16> Arena;

unsigned int BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add(Arena* apThis, const HavokBodySaveLoad_1402bdc80& arElem)
{
    new (apThis->Reserve()) HavokBodySaveLoad_1402bdc80(arElem);
    return apThis->Size - 1;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add
#pragma pop_macro("BSTObjectArenaHeapAlloc_1402bdc80")
#pragma pop_macro("BSTObjectArena_1402bdc80")
#pragma pop_macro("HavokBodySaveLoad_1402bdc80")

// @f4 0x1402bdd20
namespace ns_BSTObjectArena_Add_BGSBodyPartDefs_LIMB_ENUM {
void* BSTObjectArena_Reserve_BSDismember_2(void*, void*);

int BSTObjectArena_Add_BGSBodyPartDefs_LIMB_ENUM(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_BSDismember_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_Add_BGSBodyPartDefs_LIMB_ENUM

// @f4 0x1402bdd50
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager_DismemberState {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager_DismemberState

// @f4 0x1402bde10
namespace ns_BSDismembermentExtraData_AddObjectForBodyPart {
// addr: 0x1402bde10
// src: reasoned from disassembly and shared BSTArray RTTI

struct Obj { uint8_t pad[8]; long refs; };
struct Group : public BSTArrayHeapAllocator { BSTArrayBase base; };
struct Extra { uint8_t pad[0x18]; Group groups[1]; };

void BSDismembermentExtraData_AddObjectForBodyPart(Extra* self, int32_t limb, Obj* obj)
{
    Group* g = &self->groups[limb];
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(g);
    uint32_t index = g->base.AddUninitialized(functor, g->capacity, 8);
    if (index != 0xffffffff) {
        Obj** slot = (Obj**)g->data + index;
        if (slot) {
            *slot = obj;
            if (obj) _InterlockedIncrement(&obj->refs);
        }
    }
}
}   // namespace ns_BSDismembermentExtraData_AddObjectForBodyPart

// @f4 0x1402bde80
namespace ns_BSTArray_AddUninitialized_BSDismember {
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
}   // namespace ns_BSTArray_AddUninitialized_BSDismember

// @f4 0x1402bdec0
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

// @f4 0x1402bdf00
namespace ns_BSTArray_AddUninitialized_BSDismember_2 {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSizeC0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
}
}   // namespace ns_BSTArray_AddUninitialized_BSDismember_2

// @f4 0x1402bdf40
namespace ns_BSTArray_AddUninitialized_BSDismember_3 {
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
}   // namespace ns_BSTArray_AddUninitialized_BSDismember_3

// @f4 0x1402bdf80
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember {
struct BoundObject
{
    virtual ~BoundObject();
    virtual void DeleteThis();

    long references;
};

struct BindingSlots
{
    BoundObject* objects[6];
    void* contexts[7];
};

struct ObjectBinding
{
    BoundObject* object;
    void* context;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember(const BindingSlots& source, uint32_t index);
};

void ObjectBinding::BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember(const BindingSlots& source, uint32_t index)
{
    BoundObject* previous = object;
    if (previous && !_InterlockedDecrement(&previous->references))
        previous->DeleteThis();

    memcpy_s(&object, sizeof(object), &source.objects[index], sizeof(object));
    context = source.contexts[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember

// @f4 0x1402bdfe0
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember_2 {
struct EntryPair
{
    uint64_t key;
    uint64_t value;
};

struct EntryTable
{
    uint64_t keys[6];
    uint64_t values[7];
};

void BSFixedString_dtor(EntryPair* entry);

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember_2(EntryPair* entry, const EntryTable* table, uint32_t index)
{
    BSFixedString_dtor(entry);
    memcpy_s(&entry->key, sizeof(entry->key), &table->keys[index], sizeof(entry->key));
    entry->value = table->values[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember_2

// @f4 0x1402be030
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSDismember {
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
    void* BSTScatterTableHeapAllocator_Allocate_BSDismember(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSDismember(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSDismember

// @f4 0x1402be080
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Allocate {
uint64_t BSTAlignedHeapArrayAllocatorBase_Allocate(uint64_t, uint8_t, uint32_t, uint32_t);

uint64_t BSTAlignedHeapArrayAllocator_AllocatorFunctor_Allocate(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    return BSTAlignedHeapArrayAllocatorBase_Allocate(value1, 16, static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3));
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Allocate

// @f4 0x1402be1a0
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Begin {
struct BlockIterator {
    char* current;
    void* block;

    BlockIterator(char* current, void* block) : current(current), block(block) {}
    BlockIterator(const BlockIterator& other) : current(other.current), block(other.block) {}
};

// A chain of fixed-size blocks; the last pointer of each block links to the next one.
struct BlockChain {
    void* firstBlock;
    void* unknown08;
    char* currentBlock;
    void* unknown18;
    char* start;
    char* current;

    char* GetStart() const
    {
        char* at = start;
        if (currentBlock) {
            char** link = reinterpret_cast<char**>(currentBlock + 0x380);
            if (at >= reinterpret_cast<char*>(link) && *link)
                at = *link;
        }
        return at;
    }

    BlockIterator GetPosition() const;
};

// src: reasoned name (returns the position of the chain's cursor, stepping into the next block at a block's end)
BlockIterator BlockChain::GetPosition() const
{
    return current == start ? BlockIterator(GetStart(), 0)
                            : BlockIterator(firstBlock ? current : 0, firstBlock);
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Begin

// @f4 0x1402be210
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Begin_void {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700(const uintptr_t* fields, uint64_t* result) {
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
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x1402be290
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Clear {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_DismemberCSDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Clear

// @f4 0x1402be2c0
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

void NiCamera::BSTArray_NiNode_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Clear

// @f4 0x1402be2f0
namespace ns_BSTArray_Clear_BSDismember {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long refCount;                  // 0x08
};

struct Element
{
    RefCounted* object;   // 0x00
    char pad[0xb8];
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array) throw();

struct Array
{
    void BSTArray_Clear_BSDismember(bool freeMemory);

    Element* data;        // 0x00
    char pad[8];
    uint32_t size;                  // 0x10
};

void Array::BSTArray_Clear_BSDismember(bool freeMemory)
{
    Element* it = data;
    if (it) {
        uint32_t count = size;
        if (count) {
            for (uint64_t n = count; n; --n, ++it) {
                RefCounted* obj = it->object;
                if (obj && AtomicDecrement(&obj->refCount) == 0)
                    obj->Destroy();
            }
        }
        if (freeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(this);
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSDismember

// @f4 0x1402be370
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x1402be3f0
namespace ns_BSTObjectArena_Clear_BSDismember {
struct RefObj {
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
    RefObj* ptr;
    uint64_t tailData[1];
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[16];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSDismember

// @f4 0x1402be540
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear {
// addr: 0x1402be540
// src: reasoned name: pool clear / release

struct Node {
    uint8_t data[0x380];
    Node* next;
};

struct Pool {
    Node* head;      // 0x00
    void* sentinel;           // 0x08
    Node* end;       // 0x10
    Node* freeList;  // 0x18
    void* field20;            // 0x20
    uint8_t* cursor;          // 0x28
    int32_t count;            // 0x30
};

void BSTObjectArenaHeapAlloc_Deallocate(Pool* self, Node* item);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear(Pool* self, bool flag)
{
    Node* node;
    Node* next;

    while (self->count != 0) {
        node = self->head;
        self->cursor += 0x38;
        Node** nextp = &node->next;
        if (self->cursor >= (uint8_t*)nextp) {
            next = *nextp;
            if (node == self->end) {
                self->field20 = 0;
                self->cursor = 0;
                self->sentinel = self;
                self->end = 0;
            } else {
                self->cursor = (uint8_t*)next;
            }
            if (flag) {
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
        next = self->head->next;
        if (self->head == self->end) {
            self->field20 = 0;
            self->cursor = 0;
            self->sentinel = self;
            self->end = 0;
        } else {
            self->cursor = (uint8_t*)next;
        }
        if (flag) {
            BSTObjectArenaHeapAlloc_Deallocate(self, self->head);
        } else {
            self->head->next = self->freeList;
            self->freeList = self->head;
        }
        self->head = next;
    }

    self->end = 0;
    self->field20 = 0;
    self->cursor = 0;
    self->sentinel = self;

    if (flag && self->freeList != 0) {
        do {
            node = self->freeList;
            next = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, self->freeList);
            self->freeList = next;
        } while (self->freeList != 0);
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear

// @f4 0x1402be670
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Clear {
struct RefObj {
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
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[16];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Clear

// @f4 0x1402be7c0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSDismember {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSDismember: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSDismember();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSDismember()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSDismember

// @f4 0x1402be800
namespace ns_BSTObjectArena_ClearFront_BSDismember {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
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

// One 16-byte entry of the queue: a reference-counted pointer and an 8-byte value.
struct PointerQueueEntryE800
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08
};

// One page of the queue: 16 entries, then the link to the next page.
struct PointerQueuePageE800
{
	PointerQueueEntryE800  m_items[16];  // 000
	PointerQueuePageE800*  m_next;       // 100
};

struct PointerQueueE800;

void BSTObjectArena_RemoveHeadPage_BSDismember(PointerQueueE800* a_queue, bool a_arg);

// A queue of 16-byte entries kept in pages; BSTObjectArena_ClearFront_BSDismember drops the front entry.
struct PointerQueueE800
{
	PointerQueuePageE800*  m_frontPage;  // 00
	void*                  unk08;        // 08
	void*                  unk10;        // 10
	void*                  unk18;        // 18
	void*                  unk20;        // 20
	PointerQueueEntryE800* m_front;      // 28
	int                    m_count;      // 30

	void BSTObjectArena_ClearFront_BSDismember(bool a_arg);
};

void PointerQueueE800::BSTObjectArena_ClearFront_BSDismember(bool a_arg)
{
	m_front->m_object.Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 16) {
		BSTObjectArena_RemoveHeadPage_BSDismember(this, a_arg);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSDismember

// @f4 0x1402be860
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront {
struct MessageSlot
{
    uint64_t payload[7];
};

struct MessageBlock
{
    MessageSlot messages[16];
    MessageBlock* next;
};

struct MessageQueue
{
    MessageBlock* head;
    MessageBlock** tailLink;
    MessageBlock* tail;
    MessageBlock* reusable;
    MessageSlot* writeCursor;
    MessageSlot* readCursor;
    uint32_t size;
};

void BSTObjectArenaHeapAlloc_Deallocate(MessageQueue* queue, MessageBlock* block);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront(MessageQueue* queue, bool releaseBlock)
{
    ++queue->readCursor;
    MessageBlock* block = queue->head;
    if (queue->readCursor >= block->messages + 16)
    {
        MessageBlock* next = block->next;
        if (block == queue->tail)
        {
            queue->tailLink = &queue->head;
            queue->writeCursor = 0;
            queue->readCursor = 0;
            queue->tail = 0;
        }
        else
        {
            queue->readCursor = next->messages;
        }

        if (releaseBlock)
        {
            BSTObjectArenaHeapAlloc_Deallocate(queue, block);
        }
        else
        {
            block->next = queue->reusable;
            queue->reusable = queue->head;
        }
        queue->head = next;
    }
    --queue->size;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront

// @f4 0x1402be8f0
namespace ns_BSTObjectArena_ClearFront_BSDismember_2 {
uint64_t BSTObjectArena_RemoveHeadPage_BSDismember_3(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTObjectArena_ClearFront_BSDismember_2(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface_25*>(value201)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + 8);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value521 < (value401 - 0xffffffffffffff80ULL)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return (value401 - 0xffffffffffffff80ULL);
    } else {
        const uint64_t callResult651 = BSTObjectArena_RemoveHeadPage_BSDismember_3(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return callResult651;
    }
}
}   // namespace ns_BSTObjectArena_ClearFront_BSDismember_2

// @f4 0x1402be950
namespace ns_BSTBTreePolicy_ClearImpl_BSDismember {
struct Chunk
{
    void* entries[6];
    Chunk* nextFree;
};

struct ChunkPool
{
    void* allocator;
    uint32_t liveCount;
    uint32_t allocatedCount;
    Chunk* root;
    Chunk* freeList;
};

void BSTBTreePolicy_ClearNode_BSDismember(ChunkPool* pool, Chunk** root, uint32_t* traversalState, bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(ChunkPool* pool, Chunk* chunk);

void BSTBTreePolicy_ClearImpl_BSDismember(ChunkPool* pool, bool releaseStorage)
{
    uint32_t traversalState;
    BSTBTreePolicy_ClearNode_BSDismember(pool, &pool->root, &traversalState, releaseStorage);
    if (releaseStorage)
    {
        Chunk* chunk = pool->freeList;
        while (chunk)
        {
            Chunk* released = chunk;
            chunk = chunk->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(pool, released);
        }
    }
    pool->liveCount = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSDismember

// @f4 0x1402be9b0
namespace ns_BSTBTreePolicy_ClearImpl_BSDismember_2 {
extern void BSTBTreePolicy_ClearNode_BSDismember_2(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSDismember_2(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSDismember_2(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSDismember_2

// @f4 0x1402bea50
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSDismember {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSDismember(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSDismember

// @f4 0x1402beaa0
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate {
class PinnedArrayAllocator;
void BSTAlignedHeapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedHeapArrayAllocatorBase_Deallocate(allocator);
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate

// @f4 0x1402beab0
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

// @f4 0x1402beaf0
namespace ns_BSTBTreePolicy_DeleteNode_BSDismember {
struct Entry
{
    uint8_t unknown000[0x30];
    Entry* unknown030;
    uint8_t unknown038[0x30];
    int32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0xc];
    int32_t unknown00c;
    uint8_t unknown010[0x8];
    Entry* unknown018;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object*, Entry*, bool);

void BSTBTreePolicy_DeleteNode_BSDismember(Object* object, Entry* entry, bool flag)
{
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, entry, flag);
        object->unknown00c -= 6;
        return;
    }
    Entry* previous = object->unknown018;
    entry->unknown068 = 0;
    entry->unknown030 = previous;
    object->unknown018 = entry;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSDismember

// @f4 0x1402beb30
namespace ns_BSTBTreePolicy_DeleteNode_BSDismember_2 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSDismember_2(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSDismember_2

// @f4 0x1402beba0
namespace ns_BSTArray_DestructItems_BSDismember {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
};

struct Slot
{
    RefCountedObject* object;
    uint8_t refCount[0xb8];
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_DestructItems_BSDismember(SlotArray* array, uint32_t index, uint32_t count)
{
    Slot* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSDismember

// @f4 0x1402bebf0
namespace ns_BSTArray_DestructItems_BSDismember_2 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_BSDismember_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSDismember_2

// @f4 0x1402bee90
namespace ns_BSDismember_FindRootFunctor_DoFind {
class NiNode;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class ScrapHeap;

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
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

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

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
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

struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pHeap;  // inferred allocator state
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

    bool found = rMap.Contains(apNode->m_kName);
    if (found || count > 1 || (count == 1 && RootCount == 0))
    {
        pRoot = apNode;
        RootCount = count;
    }
    return found;
}
}   // namespace ns_BSDismember_FindRootFunctor_DoFind

// @f4 0x1402c0060
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x380];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x380) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x388);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x38;
    return slot;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve

// @f4 0x1402c00f0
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

struct ItemPool
{
    ItemPoolHeap allocator;
    ItemPoolBlock** tail;
    ItemPoolBlock* current;
    ItemPoolBlock* freeBlocks;
    void** cursor;
    ItemPoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaHeapAlloc_Allocate(ItemPoolHeap* allocator, size_t size);

// src: reasoned name (hands out the next slot, chaining a new block when the current one is full)
void** BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(ItemPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 16) {
        ItemPoolBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = static_cast<ItemPoolBlock*>(BSTObjectArenaHeapAlloc_Allocate(&pool->allocator, sizeof(ItemPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first)
            pool->first = block;
    }
    ++pool->count;
    return pool->cursor++;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve

// @f4 0x1402c0180
namespace ns_BSTObjectArena_Reserve_BSDismember_2 {
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, uint32_t size, uint32_t align);

struct BSTObjectArena_Reserve_BSDismember_2_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve_BSDismember_2(BSTObjectArena_Reserve_BSDismember_2_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate_u_int64_u_int64(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSDismember_2

// @f4 0x1402c0270
namespace ns_BSTScatterTableKernel_SetAt_BSDismember_2 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSDismember(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSDismember_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSDismember(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDismember_2

// @f4 0x1402c03d0
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_u_int {
struct Allocator;
struct InternedString;
struct EntryValue;

struct EntryBlock
{
    InternedString* keys[6];
    EntryBlock* next;
    EntryValue* values[6];
    uint32_t count;
};

struct BlockTable
{
    Allocator* allocator;
    uint32_t size;
    uint32_t capacity;
    EntryBlock* root;
    EntryBlock* freeBlocks;
};

EntryBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTable* table, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSDismember_4(BlockTable* table, EntryBlock** root, const InternedString* key,
                   const EntryValue* value, uint32_t* insertionIndex, bool insert);

inline EntryBlock* AcquireBlock(BlockTable* table)
{
    EntryBlock* block = table->freeBlocks;
    if (block)
        table->freeBlocks = block->next;
    else
    {
        block = BSTObjectArenaScrapAlloc_Allocate(table, 128);
        table->capacity += 6;
    }
    block->count = 0;
    return block;
}

bool BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_u_int(BlockTable* table, const InternedString* key, const EntryValue* value)
{
    if (!table->root)
    {
        EntryBlock* root = AcquireBlock(table);
        table->root = root;
        root->next = 0;
    }

    uint32_t insertionIndex;
    return BSTBTreePolicy_InsertEntry_BSDismember_4(table, &table->root, key, value, &insertionIndex, true);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_u_int

// @f4 0x1402c0460
namespace ns_BSTBTreePolicy_SetAtImpl_BSDismember_2 {
// BSTBTreePolicy_SetAtImpl_BSDismember_2: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (BSTObjectArenaScrapAlloc_Allocate, 0x80 bytes, counting 6 more units), emptied and made the root;
// then BSTBTreePolicy_InsertEntry_BSDismember_3 inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BlockMap
{
    void BSTBTreePolicy_SetAtImpl_BSDismember_2(void* key, void* value);
    MapBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);   // allocates a block
    void BSTBTreePolicy_InsertEntry_BSDismember_3(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t units;
    MapBlock* root;
    MapBlock* spare;
};

void BlockMap::BSTBTreePolicy_SetAtImpl_BSDismember_2(void* key, void* value)
{
    if (!root)
    {
        MapBlock* block = spare;
        if (block)
        {
            spare = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(MapBlock));
            units += 6;
        }
        block->count = 0;
        root = block;
        block->next = 0;
    }
    InsertResult* result;
    BSTBTreePolicy_InsertEntry_BSDismember_3(&root, key, value, &result, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSDismember_2

// @f4 0x1402c04f0
namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember_2 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1402c04f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSDismember(HashMap_1402c04f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSDismember(HashMap_1402c04f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSDismember_2(HashMap_1402c04f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSDismember(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSDismember(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember_2

// @f4 0x1402c05b0
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSDismember {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

extern "C" void BSTBTreePolicy_Node_SetFromAccum_BSDismember(uint8_t* self, uint32_t index, uint8_t* src)
{
    uint8_t* slot = self + (static_cast<uint64_t>(index) * 8);
    if (slot != nullptr) {
        BSFixedString_ctor_BSFixedString(slot, src);
    }
    uint64_t value = *reinterpret_cast<uint64_t*>(src + 8);
    uint32_t next = index + 1;
    *reinterpret_cast<uint64_t*>(self + static_cast<uint64_t>(next) * 8 + 0x30) = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSDismember

// @f4 0x1402c0730
namespace ns_BSTBTreePolicy_ShiftRight_BSDismember {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void BSTBTreePolicy_ShiftRight_BSDismember(uint64_t* elements, uint32_t index, uint32_t count)
{
    uint32_t remaining = count - index;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(elements + index + 1, size, elements + index, size);
    memmove_s(elements + index + 8, size, elements + index + 7, size);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSDismember

// @f4 0x1402c07a0
namespace ns_BSTBTreePolicy_ShiftRight_BSDismember_2 {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void BSTBTreePolicy_ShiftRight_BSDismember_2(EntrySlots* slots, uint32_t first, uint32_t end)
{
    const uint32_t count = end - first;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(slots->entries[0]);
        Entry** entries = slots->entries + first;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = first;
        memmove_s(&slots->metadata[firstSlot + 1], bytes, &slots->metadata[firstSlot], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSDismember_2

// @f4 0x1402c0830
namespace ns_BSDismembermentLimbExtraData_Tag {
// src: reasoned name

extern unsigned char BSDismembermentLimbExtraData_sTag[];

void* BSDismembermentLimbExtraData_Tag()
{
    return BSDismembermentLimbExtraData_sTag;
}
}   // namespace ns_BSDismembermentLimbExtraData_Tag

// @f4 0x1402c0840
namespace ns_BSDismember_BSShaderDismembermentExtraData_Tag {
// src: reasoned name

extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* BSDismember_BSShaderDismembermentExtraData_Tag()
{
    return BSDismember_BSShaderDismembermentExtraData_sTag;
}
}   // namespace ns_BSDismember_BSShaderDismembermentExtraData_Tag

// @f4 0x1402c0850
namespace ns_BSShaderMaterialExtraData_Tag {
// src: reasoned name

extern unsigned char BSShaderMaterialExtraData_TagS[];

void* BSShaderMaterialExtraData_Tag()
{
    return BSShaderMaterialExtraData_TagS;
}
}   // namespace ns_BSShaderMaterialExtraData_Tag

// @f4 0x1402c09b0
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_begin_BSDismember {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700_1402c09b0(const uintptr_t* fields, uint64_t* result) {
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
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_begin_BSDismember

// @f4 0x1429bfad0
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

// @f4 0x1429bfb00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismember {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismember(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismember

// @f4 0x1429bfb10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember

// @f4 0x1429bfb20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2

// @f4 0x1429bfb30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3

// @f4 0x1429bfb40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4

// @f4 0x1429bfb50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5

// @f4 0x1429bfb60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6

// @f4 0x1429bfb70
namespace ns_init_BGSDismembermentManager_bDisplayCutPlanes {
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
extern Setting BGSDismembermentManager_bDisplayCutPlanes;   // INISetting "bDisplayCutPlanes:Dismemberment"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDismembermentManager_bDisplayCutPlanes();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCutPlanes:Dismemberment": registers it with the INISettingCollection.
// src: STRING "bDisplayCutPlanes:Dismemberment" (the key of the setting at BGSDismembermentManager_bDisplayCutPlanes)
void InitINISetting_bDisplayCutPlanes_Dismemberment()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDismembermentManager_bDisplayCutPlanes);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDismembermentManager_bDisplayCutPlanes);
}
}   // namespace ns_init_BGSDismembermentManager_bDisplayCutPlanes

// @f4 0x1429bfbd0
namespace ns_init_BGSDismembermentManager_iNumSteps {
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
extern Setting BGSDismembermentManager_iNumSteps;   // INISetting "iNumSteps:Dismemberment"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDismembermentManager_iNumSteps();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iNumSteps:Dismemberment": registers it with the INISettingCollection.
// src: STRING "iNumSteps:Dismemberment" (the key of the setting at BGSDismembermentManager_iNumSteps)
void InitINISetting_iNumSteps_Dismemberment()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDismembermentManager_iNumSteps);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSDismembermentManager_iNumSteps);
}
}   // namespace ns_init_BGSDismembermentManager_iNumSteps

// @f4 0x1429bfc30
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

// @f4 0x1429bfc50
namespace ns_init_BSDismembermentLimbExtraData_ms_RTTI {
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
}   // namespace ns_init_BSDismembermentLimbExtraData_ms_RTTI

// @f4 0x1429bfc70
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

// @f4 0x1429bfca0
namespace ns_init_BSDismembermentLimbExtraData_sTag {
extern unsigned char BSDismembermentLimbExtraData_sTag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSDismembermentLimbExtraData_sTag();

void init_BSDismembermentLimbExtraData_sTag()
{
    BSFixedString_ctor_char(BSDismembermentLimbExtraData_sTag, "LMB");
    atexit_atonexit(atexit_BSDismembermentLimbExtraData_sTag);
}
}   // namespace ns_init_BSDismembermentLimbExtraData_sTag

// @f4 0x1429bfcd0
namespace ns_init_DEG_15_BSDismember {
extern float DEG_1_BSDismember;
extern float real_41700000;
extern float DEG_15_BSDismember;

void init_DEG_15_BSDismember()
{
	DEG_15_BSDismember = real_41700000 * DEG_1_BSDismember;
}
}   // namespace ns_init_DEG_15_BSDismember

// @f4 0x1429bfcf0
namespace ns_init_DEG_1_BSDismember {
extern float DEG_TO_RAD_BSDismember;
extern float DEG_1_BSDismember;

void init_DEG_1_BSDismember()
{
    DEG_1_BSDismember = DEG_TO_RAD_BSDismember;
}
}   // namespace ns_init_DEG_1_BSDismember

// @f4 0x1429bfd10
namespace ns_init_DEG_90_BSDismember {
extern float DEG_1_BSDismember;
extern float real_42b40000;
extern float DEG_90_BSDismember;

void init_DEG_90_BSDismember()
{
	DEG_90_BSDismember = real_42b40000 * DEG_1_BSDismember;
}
}   // namespace ns_init_DEG_90_BSDismember

// @f4 0x1429bfd30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSDismember {
extern unsigned char EmptyIdentifierSC_BSDismember[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDismember()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSDismember, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSDismember

// @f4 0x1429bfd40
namespace ns_init_BSDismember_bDebugDismemberments {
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
extern Setting BSDismember_bDebugDismemberments;   // INISetting "bDebugDismemberments:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSDismember_bDebugDismemberments();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugDismemberments:General": registers it with the INISettingCollection.
// src: STRING "bDebugDismemberments:General" (the key of the setting at BSDismember_bDebugDismemberments)
void InitINISetting_bDebugDismemberments_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSDismember_bDebugDismemberments);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSDismember_bDebugDismemberments);
}
}   // namespace ns_init_BSDismember_bDebugDismemberments

// @f4 0x1429bfda0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismember {
extern float fHk2BSScaleSC_BSDismember;
extern float fBS2HkScaleSC_BSDismember;

float init_bhkConvert_fBS2HkScaleSC_BSDismember()
{
    fBS2HkScaleSC_BSDismember = 1.0f / fHk2BSScaleSC_BSDismember;
    return 1.0f / fHk2BSScaleSC_BSDismember;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismember

// @f4 0x1429bfdc0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember {
extern float DEG_15_BSDismember;
extern float fMaxAngleToConsiderForwardC_BSDismember;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember()
{
    fMaxAngleToConsiderForwardC_BSDismember = DEG_15_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember

// @f4 0x1429bfde0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember {
extern float DEG_15_BSDismember;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember = DEG_15_BSDismember;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember

// @f4 0x1429bfe00
namespace ns_init_Movement_Constants_fSmallAngleS_BSDismember {
extern float DEG_1_BSDismember;
extern float fSmallAngleS_BSDismember;

void init_Movement_Constants_fSmallAngleS_BSDismember()
{
    fSmallAngleS_BSDismember = DEG_1_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSDismember

// @f4 0x1429bfe20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismember {
extern float DEG_1_BSDismember;
extern float fSmallAngleSpeedS_BSDismember;

void init_Movement_Constants_fSmallAngleSpeedS_BSDismember()
{
    fSmallAngleSpeedS_BSDismember = DEG_1_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismember

// @f4 0x1429bfe40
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

// @f4 0x1429bfe70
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
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember

// @f4 0x142b61fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember

// @f4 0x142b61fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_2

// @f4 0x142b61fc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_3

// @f4 0x142b61fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_4

// @f4 0x142b61fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_5

// @f4 0x142b61ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismember_6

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

// The INI setting "bDebugDismemberments:General".
extern SettingT<INISettingCollection> BSDismember_bDebugDismemberments;

// Exit-time destructor of the INI setting "bDebugDismemberments:General".  src: STRING "bDebugDismemberments:General" (the setting's key)
void DestroyINISetting_bDebugDismemberments_General()
{
    BSDismember_bDebugDismemberments.~SettingT();
}
}   // namespace ns_atexit_BSDismember_bDebugDismemberments
