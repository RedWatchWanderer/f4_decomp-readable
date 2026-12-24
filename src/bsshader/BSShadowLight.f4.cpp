// Functions of bsshader/BSShadowLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1428c9580
namespace ns_BSShadowLight_AccumulateShadowMap {
template<class T, class Allocator, unsigned N>
class BSTObjectArena : private Allocator {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
public:
    ~BSTObjectArena();
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
};

namespace DirectX {
struct __declspec(align(16)) XMFLOAT4A { float x, y, z, w; };
}
namespace CullingJob { struct SubGroup; }
class BSCuller;
class NiCamera;
class BSCompoundFrustum;

class BSCullingGroup {
    struct CullerArenaAlloc {};
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis, bCallFadeNodeOnVisible, bIgnorePrecull;
public:
    BSCullingGroup() : pCurN(0), pCurP1(0), pCurP2(0), pCompoundFrustum(0),
        pCamera(0), bUseExistingVis(false), bCallFadeNodeOnVisible(false), bIgnorePrecull(true) {}
    ~BSCullingGroup() { Cleanup(true, true); }
    void StartAdding(const NiCamera*);
    void SetCamera(const NiCamera*);
    void SetClipPlanes(const class NiFrustumPlanes&);
    void SetCompoundFrustum(BSCompoundFrustum*);
    void Add(class NiAVObject*,const class NiBound&,unsigned);
    void Process(bool);
    void AccumulatePasses(class BSShaderAccumulator*) const;
    void Cleanup(bool,bool);
    void SetUseExistingVis(bool use) { bUseExistingVis = use; }
};

class NiBound { float center[3], radius; };
class NiAVObject {
public:
    char objectAndTransforms[0xb0];
    NiBound m_kWorldBound;
};
class NiAccumulator {
public:
    char refObject[16];
    const NiCamera* m_pkCamera;
};
class BSShaderAccumulator : public NiAccumulator {
public:
    void ClearDebugStats();
};
class NiFrustumPlanes { float planes[28]; };
class BSCullingProcess {
public:
    char cameraAndFrustum[0xac];
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
    char cullModesAndRoomMap[104];
    BSCompoundFrustum* pCompoundFrustum;
    void SetAccumulator(NiAccumulator*);
};
class BSShadowLight {
public:
    struct ShadowMapData {
        float kProjection[16];
        NiCamera* spCamera;
        BSShaderAccumulator* spAccumulator;
        int iShadowMap, iShadowMapIndex;
        NiFrustumPlanes kClipPlanes;
        float fUnitsPerTexel;
        int iUnitsPerTexel;
        unsigned kShadowMapRect[4];
        BSCullingProcess* pCullingProcess;
    };
    char lightAndShadowData[440];
    struct : BSTArrayHeapAllocator, BSTArrayBase {
        NiAVObject* operator[](unsigned i) const { return static_cast<NiAVObject**>(data)[i]; }
        bool ContainsBefore(NiAVObject* obj, unsigned end) const {
            for (unsigned j = 0; j < end; ++j)
                if ((*this)[j] == obj) return true;
            return false;
        }
    } kSceneAccumA;
    void AccumulateShadowMap(ShadowMapData&, BSCullingGroup*);
};
// src: PC_PDB_2019 0x1428c9580
void BSShadowLight::AccumulateShadowMap(ShadowMapData& aData, BSCullingGroup* apFullCuller) {
    aData.spAccumulator->ClearDebugStats();
    bool hasScene = kSceneAccumA.size != 0;
    aData.spAccumulator->m_pkCamera = aData.spCamera;
    aData.pCullingProcess->SetAccumulator(aData.spAccumulator);
    if (hasScene) {
        BSCullingGroup kculler;
        kculler.StartAdding(aData.spCamera);
        if (aData.pCullingProcess->bCustomCullPlanes)
            kculler.SetClipPlanes(aData.pCullingProcess->kCustomCullPlanes);
        kculler.SetCompoundFrustum(aData.pCullingProcess->pCompoundFrustum);
        for (unsigned i = 0; i < kSceneAccumA.size; ++i) {
            NiAVObject* obj = kSceneAccumA[i];
            if (!kSceneAccumA.ContainsBefore(obj, i) && obj)
                kculler.Add(obj, obj->m_kWorldBound, 0);
        }
        kculler.Process(false);
        kculler.AccumulatePasses(aData.spAccumulator);
        kculler.Cleanup(true, true);
    } else if (apFullCuller) {
        apFullCuller->SetCamera(aData.spCamera);
        apFullCuller->SetCompoundFrustum(aData.pCullingProcess->pCompoundFrustum);
        if (aData.pCullingProcess->bCustomCullPlanes)
            apFullCuller->SetClipPlanes(aData.pCullingProcess->kCustomCullPlanes);
        apFullCuller->SetUseExistingVis(false);
        apFullCuller->Process(false);
        apFullCuller->AccumulatePasses(aData.spAccumulator);
    }
}
}   // namespace ns_BSShadowLight_AccumulateShadowMap

// @f4 0x1428c9e00
namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_Clear {
// The engine's reference-counted base: a vtable, then the count (layout inferred from how this function uses it).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

// A smart pointer that drops its reference when it goes away (layout inferred from how this function uses it).
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

class BSShadowLight {
public:
	// One shadow map of the light: 240 bytes, two reference-counted objects at offsets 64 and 72 (size and members
	// inferred from this function, not from the PDB). The other bytes are not used by this function and their
	// fields are not known yet.
	struct ShadowMapData {
		uint8_t header[0x40];
		NiPointer<NiRefObject> spFirst;
		NiPointer<NiRefObject> spSecond;
		uint8_t trailer[0xA0];
	};
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1428c9e00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x1428c9e00
template <>
void BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_Clear

// @f4 0x1428c9e90
namespace ns_BSTArray_ConstructDefaultItems_BSShadowLight {
class NiPlane {
public:
    NiPlane();
    float normal[3];
    float constant;
};

class NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
};

template <class T> struct NiRect {
    T left, right, top, bottom;
    NiRect() : left(0), right(0), top(0), bottom(0) {}
};

template <class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class NiCamera;
class BSShaderAccumulator;
class BSCullingProcess;
extern unsigned int BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(void *self);
namespace BSGraphics { class RenderTargetManager; }
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class BSShadowLight {
public:
    struct ShadowMapData {
        __declspec(align(16)) float kProjection[4][4];
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        int iShadowMap, iShadowMapIndex;
        NiFrustumPlanes kClipPlanes;
        float fUnitsPerTexel;
        int iUnitsPerTexel;
        NiRect<unsigned> kShadowMapRect;
        BSCullingProcess* pCullingProcess;
        bool bVisible, bClearRenderTarget, bResolveRenderTarget;

        ShadowMapData() : fUnitsPerTexel(0.0f),
            iUnitsPerTexel(0), kShadowMapRect(), pCullingProcess(0),
            bVisible(false), bClearRenderTarget(false), bResolveRenderTarget(false) {
            iShadowMap = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
            iShadowMapIndex = 0;
        }
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1428c9e90
void BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSShadowLight::ShadowMapData* next = static_cast<BSShadowLight::ShadowMapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSShadowLight::ShadowMapData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSShadowLight

// @f4 0x1428ca090
namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_SetSize {
// The engine's reference-counted base (layout inferred from the matched Clear sibling).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

template <class T>
class NiPointer {
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

class BSShadowLight {
public:
	// Same layout as the matched Clear at 0x1428c9e00 (inferred from that function).
	struct ShadowMapData {
		uint8_t header[0x40];
		NiPointer<NiRefObject> spFirst;
		NiPointer<NiRefObject> spSecond;
		uint8_t trailer[0xA0];
	};
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// src: PC_PDB_2019 0x1428ca090
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);
};

typedef BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator> ShadowMapDataArray;

void BSTArray_ConstructDefaultItems_BSShadowLight(ShadowMapDataArray* apSelf, uint32_t aiStartIndex, uint32_t aiCount);
void BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_DestructItems(ShadowMapDataArray* apSelf, uint32_t aiStartIndex, uint32_t aiCount);

// Resizes the array to aiNewSize elements. Returns false only when the block could not grow.
// src: PC_PDB_2019 0x1428ca090
template <>
bool ShadowMapDataArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		// Zero path inlines element destruction (same release order as Clear); does not free the block.
		BSShadowLight::ShadowMapData* pItems = static_cast<BSShadowLight::ShadowMapData*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~ShadowMapData();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSShadowLight::ShadowMapData));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSShadowLight::ShadowMapData));
		}
		if (bResult) {
			BSTArray_ConstructDefaultItems_BSShadowLight(this, size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, size - aiNewSize);
	} else {
		BSTArray_ConstructDefaultItems_BSShadowLight(this, size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_SetSize
