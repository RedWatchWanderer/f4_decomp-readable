// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPointer_NiTexture.h"
#include "NiTransform.h"
#include <type_traits>
#include <stdint.h>
#include <xmmintrin.h>
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include "shared/ArrayCount.h"
#include "shared/HandleOwner.h"
#include "shared/NiColor.h"
#include "shared/NiFrustum.h"
#include "shared/OwnedRef.h"
#include "shared/PointerEntry.h"
#include "shared/RefBase.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "NiPoint4.h"
#include "shared/BSTArrayIterator.h"
#include "NiExtraData.h"
#include "NiObjectNET.h"
#include "shared/NiTObjectArray.h"
#include "shared/BSTArrayIteratorBase.h"
#include "fields/ShadowSceneNode.h"
#include "types/BSPortalGraph.h"
#include "types/ShadowSceneNode.h"
#include "types/NiCullingProcess.h"
#include "types/ScrapHeap.h"
#include "types/BSLight.h"
#include "types/NiRTTI.h"
#include "types/BSLensFlareRenderData.h"
#include "types/NiCamera.h"
#include "types/BSFogProperty.h"
#include "types/BSCullingProcess.h"
#include "types/BSFadeNode.h"
#include "types/NiNode.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiTimeController.h"
#include "types/BSMultiBoundRoom.h"
#include "types/BSCompoundFrustum.h"
#include "types/BSPortal.h"
#include "types/BSShaderPropertyLightData.h"
#include "types/BSPortalSharedNode.h"
#include "types/BSMultiBoundShape.h"
#include "types/BSMultiBound.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSShadowLight.h"
#include "layout/BSDeferredDecal_BSDFDecal.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/NiPointer_BSLight.h"

template <class L, class R> struct ArrayEqualFunctor;
namespace BSDeferredDecal { class BSDFDecal; }

// @f4 0x14280f220  bsshader/ShadowSceneNode.cpp:524
namespace ns_ShadowSceneNode_PreOnVisible {
struct BSCullingProcess;
struct ShadowSceneNode;

struct BSCullingProcess
{
	char pad00[0x18];
	unsigned __int64 m_pkCamera;
};

struct ShadowSceneNode
{
	char pad00[0x224];
	unsigned char cSceneGraphIndex;
    void PreOnVisible(BSCullingProcess& apArg1);
};

extern unsigned char BSShaderManager_St_cSceneGraph;
extern unsigned __int64 BSShaderManager_spCamera;
void BSCullingProcess_ClearSharedMap(BSCullingProcess*);

void ShadowSceneNode::PreOnVisible(BSCullingProcess& arCuller)
{
	BSCullingProcess_ClearSharedMap(&arCuller);
	unsigned char u2242 = cSceneGraphIndex;
	unsigned __int64 u182 = arCuller.m_pkCamera;
	BSShaderManager_St_cSceneGraph = (unsigned char)u2242;
	BSShaderManager_spCamera = u182;
}
}   // namespace ns_ShadowSceneNode_PreOnVisible

// @f4 0x14280f280  bsshader/ShadowSceneNode.cpp:665
namespace ns_ShadowSceneNode_AddLight_bool {
// src: PC_PDB_2019 0x14280f280 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

class NiLight;
class NiTexture;


// src: PDB 1.10.155 (the light shapes)
class BSLight
{
public:
    enum eShape
    {
        BSL_SHAPE_NONE = 0,
        BSL_SHAPE_SCREENQUAD = 1,
        BSL_SHAPE_SPHERE = 2,
        BSL_SHAPE_HEMISPHERE = 3,
        BSL_SHAPE_OVOID = 4,
        BSL_SHAPE_BOX = 5,
        BSL_SHAPE_CONE = 6
    };
};

// src: PDB 1.10.155 (both AddLight overloads and their parameters, the creation parameters' members and their
// default constructor; the defaults as the game's own copy of that constructor, 0x140322c80, stores them)
class ShadowSceneNode
{
public:
    struct LIGHT_CREATE_PARAMS
    {
        LIGHT_CREATE_PARAMS()
            : bDynamic(false),
              bShadowLight(false),
              bPortalStrict(false),
              bAffectLand(true),
              bAffectWater(true),
              bLODFade(true),
              fFOV(1.0f),
              fFalloff(1.0f),
              fNearPlane(5.0f),
              fShadowBias(0.05f),
              fRadius(128.0f),
              pRestrictedScene(0),
              bSpecular(true),
              bAttenuationOnly(false),
              bIgnoreRoughness(false),
              bIgnoreRim(false),
              bAmbientOnly(false),
              bVolumetric(false),
              fVolumetricIntensity(0.0f),
              bIsGodrayEmitter(false),
              fGodrayIntensity(1.0f),
              fGodrayNearClipDistance(-1.0f),
              uiGodrayGridResolution(1),
              pLensFlare(0),
              kShape(BSLight::BSL_SHAPE_SPHERE),
              pGoboTexture(0)
        {
        }

        bool bDynamic;
        bool bShadowLight;
        bool bPortalStrict;
        bool bAffectLand;
        bool bAffectWater;
        bool bLODFade;
        float fFOV;
        float fFalloff;
        float fNearPlane;
        float fShadowBias;
        float fRadius;
        NiAVObject* pRestrictedScene;
        bool bSpecular;
        bool bAttenuationOnly;
        bool bIgnoreRoughness;
        bool bIgnoreRim;
        bool bAmbientOnly;
        bool bVolumetric;
        float fVolumetricIntensity;
        bool bIsGodrayEmitter;
        float fGodrayIntensity;
        float fGodrayNearClipDistance;
        unsigned int uiGodrayGridResolution;
        BSLensFlareRenderData* pLensFlare;
        BSLight::eShape kShape;
        NiTexture* pGoboTexture;
        NiPoint3 kPrimitiveCenter;
        NiPoint3 kPrimitiveHalfExtents;
        NiMatrix3 kPrimitiveRot;
    };

    BSLight* AddLight(NiLight* apLight, const LIGHT_CREATE_PARAMS& aParams);
    BSLight* AddLight(NiLight* apLight, bool abDynamic);
};

// Adds the light with the default creation parameters, dynamic or not.
BSLight* ShadowSceneNode::AddLight(NiLight* apLight, bool abDynamic)
{
    LIGHT_CREATE_PARAMS params;
    params.bDynamic = abDynamic;
    return AddLight(apLight, params);
}
}   // namespace ns_ShadowSceneNode_AddLight_bool

// @f4 0x14280f890  bsshader/ShadowSceneNode.cpp:814
namespace ns_ShadowSceneNode_AddLight_BSLight {
class BSLight {
public:
    uint64_t unk00;
    volatile long m_uiRefCount;    // +0x08
    uint8_t unk0c[0x138 - 0x0c];
    uint64_t pPortalGraph;            // +0x138
};

struct Item {
    explicit Item(BSLight* a_object) : object(a_object)
    {
        if (a_object) {
            _InterlockedIncrement(&a_object->m_uiRefCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    BSLight* object;
};

struct ItemArray {
    void Push(BSLight* a_object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<Item*>(allocator.data) + index) Item(a_object);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

class ShadowSceneNode {
public:
    void AddLight(BSLight* apLight);

    uint8_t unk000[0x1a0];
    ItemArray lLightQueueAdd;     // +0x1a0
    uint8_t unk1b8[0x18];
    BSSpinLock SSNLightQueueCrit;               // +0x1d0
    uint8_t unk1d8[0x238 - 0x1d8];
    uint64_t pBSPortalGraph;                // +0x238
};

// src: PC_PDB_2019 0x14280f890
// Adds a reference to the light to the list (under the lock) and stamps the light with the node's stamp.
void ShadowSceneNode::AddLight(BSLight* apLight)
{
    SSNLightQueueCrit.Lock();
    lLightQueueAdd.Push(apLight);
    apLight->pPortalGraph = pBSPortalGraph;
    SSNLightQueueCrit.Unlock();
}
}   // namespace ns_ShadowSceneNode_AddLight_BSLight

// @f4 0x14280fa80  bsshader/ShadowSceneNode.cpp:892
namespace ns_ShadowSceneNode_AddDecal {
namespace BSDeferredDecal {

class BSDFDecal {
public:
    uint64_t unk00;
    long m_uiRefCount;
};

} // namespace BSDeferredDecal

struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ShadowSceneNode {
    void AddDecal(BSDeferredDecal::BSDFDecal* item); // src: PC_PDB_2019 0x14280fa80
    uint8_t unk00[0x1d8];
    Array DecalList;
    long DecalListLock;
};

void ShadowSceneNode::AddDecal(BSDeferredDecal::BSDFDecal* apDecal)
{
    if (apDecal == 0)
        return;

    long* lock = &this->DecalListLock;
    uint32_t spins = 0;

    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    Array& array = this->DecalList;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array.allocator);
    uint32_t index = array.base.AddUninitialized(functor, array.allocator.capacity, 8);

    if (index != 0xFFFFFFFF) {
        BSDeferredDecal::BSDFDecal** slot = reinterpret_cast<BSDeferredDecal::BSDFDecal**>(array.allocator.data) + index;
        if (slot != 0) {
            *slot = apDecal;
            _InterlockedIncrement(&apDecal->m_uiRefCount);
        }
    }

    if (lock != 0) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_ShadowSceneNode_AddDecal

// @f4 0x14280fb60  bsshader/ShadowSceneNode.cpp:901
namespace ns_ShadowSceneNode_RemoveDecal {
extern void (*imp_Sleep)(unsigned long);

struct BSDFDecal
{
    void* unk00;
};

struct BSNonReentrantSpinLock
{
    uint32_t uiLock;
};

struct DecalArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct ShadowSceneNode
{
    uint8_t unk00[0x1d8];
    DecalArray DecalList;
    BSNonReentrantSpinLock DecalListLock;
    void RemoveDecal(BSDFDecal* decal);
};

void BSTArray_Remove_BSDeferredDecal(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count);

static inline uint32_t Find(const DecalArray* decals, BSDFDecal* decal)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = decals->size;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (((BSDFDecal**)decals->data)[index] == decal)
            found = index;
    }
    return found;
}

// src: PC_PDB_2019 0x14280fb60
void ShadowSceneNode::RemoveDecal(BSDFDecal* apDecal)
{
    BSNonReentrantSpinLock* lock = &DecalListLock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock->uiLock, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            imp_Sleep(0);
        }
        else
        {
            imp_Sleep(1);
        }
    }
    _mm_mfence();

    DecalArray* array = &DecalList;
    uint32_t found = Find(array, apDecal);
    if (found < DecalList.size)
        BSTArray_Remove_BSDeferredDecal(array, found, 1);

    if (lock != 0)
    {
        _mm_mfence();
        _InterlockedExchange((long*)&lock->uiLock, 0);
    }
}
}   // namespace ns_ShadowSceneNode_RemoveDecal

// @f4 0x14280fc30  bsshader/ShadowSceneNode.cpp:920
namespace ns_ShadowSceneNode_AddAllLightsFromNode_Recurse {
class NiRTTI {public:
	const char* name;
	const NiRTTI* parent;
	bool IsKindOf(const NiRTTI* target) const
	{
		const NiRTTI* rtti = this;
		while (rtti) {
			if (rtti == target)
				return true;
			rtti = rtti->parent;
		}
		return false;
	}
};
extern const NiRTTI NiPointLight_ms_RTTI;

class NiUpdateData {public:
	float fTime;
	NiCamera* pCamera;
	void* pExtra;
	unsigned int FadeNodeDepth;
	NiUpdateData() : fTime(0.0f), pCamera(0), pExtra(0), FadeNodeDepth(0) {}
};

struct NiPoint3 {
	float x, y, z;
	NiPoint3() {}
	NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class NiLight;
class NiNode;

class NiAVObject {public:
	virtual void vf00();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;
	virtual void vf03();
	virtual NiNode* IsNode();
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
	virtual NiLight* IsLight();
	char pad[0x128 - 8];
	void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {public:
	NiAVObject** m_kChildren_m_pBase;
	unsigned short m_kChildren_m_usMaxSize;
	unsigned short m_kChildren_m_usSize;
};

class NiLight : public NiAVObject {public:
	char pad2[0x10];
	NiPoint3 kRadius;
};


class ShadowSceneNode {public:
	BSLight* AddLight(NiLight* light, bool flag);
	unsigned int AddAllLightsFromNode_Recurse(NiNode* apNode, float afDefaultRadius);
};

// src: PC_PDB_2019 0x14280fc30
unsigned int ShadowSceneNode::AddAllLightsFromNode_Recurse(NiNode* apNode, float afDefaultRadius)
{
	unsigned int itotal = 0;
	float zero = 0.0f;
	for (unsigned int i = 0; i < apNode->m_kChildren_m_usSize; i++) {
		NiAVObject* pobj = apNode->m_kChildren_m_pBase[i];
		if (!pobj)
			continue;
		NiNode* pnode = pobj->IsNode();
		if (pnode) {
			itotal += AddAllLightsFromNode_Recurse(pnode, afDefaultRadius);
			continue;
		}
		NiLight* light = pobj->IsLight();
		if (!light)
			continue;
		AddLight(light, true);
		NiUpdateData UpdateData;
		light->Update(UpdateData);
		bool isKind = light->GetRTTI()->IsKindOf(&NiPointLight_ms_RTTI);
		NiLight* pointLight = isKind ? light : 0;
		if (pointLight) {
			pointLight->kRadius = NiPoint3(afDefaultRadius, 0.0f, 0.0f);
		}
		itotal++;
	}
	return itotal;
}
}   // namespace ns_ShadowSceneNode_AddAllLightsFromNode_Recurse

// @f4 0x14280fd90  bsshader/ShadowSceneNode.cpp:1067
namespace ns_ShadowSceneNode_RemoveLight_NiLight {
class NiLight;
struct Item
{
    char pad00[0xb8];
    void* key;
};

struct BSTArray_NiPointer_BSLight
{
    Item** pBuffer;
    uint64_t capacity;
    uint32_t iSize;
    uint32_t pad;

    Item** begin() { return iSize == 0 ? 0 : pBuffer; }
    Item** end() { return iSize == 0 ? 0 : pBuffer + iSize; }
};

struct ShadowSceneNode
{
    char pad00[0x158];
    BSTArray_NiPointer_BSLight lLightList;      // 0x158
    BSTArray_NiPointer_BSLight lShadowLightList;      // 0x170
    BSTArray_NiPointer_BSLight lAmbientLightList;      // 0x188
    char pad1a0[0x318 - 0x1a0];
    uint8_t bAllowLightRemoveQueues;            // 0x318

    void ShadowSceneNode_RemoveLight_NiLight(NiLight* key);
};

void ShadowSceneNode_RemoveLight_NiPointer(ShadowSceneNode* self, Item** it, void* key);

struct Remove
{
    ShadowSceneNode* self;
    void* key;

    int operator()(Item** it)
    {
        if (*it && (*it)->key == key) {
            ShadowSceneNode_RemoveLight_NiPointer(self, it, key);
            return 0;
        }
        return 1;
    }
};

template <class F>
inline int ForEach(BSTArray_NiPointer_BSLight& arr, F& visitor)
{
    Item** it = arr.begin();
    Item** last = arr.end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visitor(it);
        if (result != 1)
            break;
    }
    return result;
}

void ShadowSceneNode::ShadowSceneNode_RemoveLight_NiLight(NiLight* apLight)
{
    if (!apLight || !bAllowLightRemoveQueues)
        return;
    Remove visitor = { this, apLight };
    if (ForEach(lLightList, visitor) == 1 && ForEach(lShadowLightList, visitor) == 1)
        ForEach(lAmbientLightList, visitor);
}
}   // namespace ns_ShadowSceneNode_RemoveLight_NiLight

// @f4 0x142810020  bsshader/ShadowSceneNode.cpp:1165
namespace ns_ShadowSceneNode_RemoveQueuedLight {


template <class T>
class NiPointer
{
public:
    T* m_pObject;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return (T*)this->data; }

    iterator begin()
    {
        T* pFirst = nullptr;
        if (this->size != 0)
            pFirst = GetData();
        return iterator(pFirst);
    }
    iterator end()
    {
        T* pLast;
        if (this->size == 0)
            pLast = nullptr;
        else
            pLast = GetData() + this->size;
        return iterator(pLast);
    }

    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    uint32_t GetIndex(const T& arItem)
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && uiFound == 0xFFFFFFFF; ++i)
        {
            if ((*this)[i].m_pObject == arItem.m_pObject)
                uiFound = i;
        }
        return uiFound;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

class BSLight
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void SetLight();
    virtual bool GetIsShadowLight();

    void RemoveFromPortalGraph();
    void RemoveAllObjects();

    uint64_t unk8;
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
    uint64_t fSpotParam;
    uint64_t unka8;
    uint64_t unkb0;
    NiPointer<NiAVObject> spLight;          // +0xb8
    uint64_t lFadeNodeList_m_pkHead;
    uint64_t lFadeNodeList_m_pkTail;
    uint64_t unkd0;
    uint64_t lFadeNodeList_pFence;
    uint64_t unke0;
    uint64_t kGeomListFence;
    uint64_t kMultiboundRooms_pBuffer;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t kPortals_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t kProcessedNodes_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    BSPortalGraph* pPortalGraph;            // +0x138
    uint64_t pCullingProcess;
    uint64_t spGeometry_m_pObject;
    uint64_t spCamera_m_pObject;
    uint64_t spGoboTexture_m_pObject;
    uint64_t unk160;
    uint64_t unk168;
    uint8_t bPointLight;
    bool bAmbientLight;                     // +0x171
    uint8_t bDynamicLight;
    uint8_t bPortalStrict;
    uint32_t unk174;
    uint64_t unk178;
    uint64_t unk180;
    BSLensFlareRenderData* pLensFlare;      // +0x188
};

class BSShadowLight : public BSLight
{
};

class NiNode
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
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
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t m_kChildren_m_pBase;
    uint64_t unk130;
    uint64_t unk138;
};

namespace BSPreCulledObjects {
void RemoveVisibilityCallBackForObj(NiAVObject* apObj);
}

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData
{
public:
    void UnregisterDynamicObject(NiAVObject* apObj);
};
}

// The MultiCellVisibilityData singleton instance.
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

class ShadowSceneNode : public NiNode
{
public:
    void RemoveQueuedLight(const NiPointer<BSLight>& apSSLight);

    bool bFrustumAddedToVis;                                                 // +0x140
    float fStoredFarClip;                                                    // +0x144
    uint32_t uiVisibleNonShadowLights;                                       // +0x148
    uint32_t uiVisibleShadowLights;                                          // +0x14c
    uint32_t uiVisibleAmbientLights;                                         // +0x150
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;          // +0x158
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;    // +0x170
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;   // +0x188
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;      // +0x1a0
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;   // +0x1b8
    uint64_t SSNLightQueueCrit;                                              // +0x1d0
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> DecalList;           // +0x1d8
    uint64_t DecalListLock;                                                  // +0x1f0
    BSLight* pSunLight;                                                      // +0x1f8
    BSLight* pCloudSunLight;                                                 // +0x200
    BSLight* pSunShadowLight;                                                // +0x208
    BSLight* pLocalSunLight;                                                 // +0x210
    float AverageLightPos[3];                                                // +0x218
    uint8_t cSceneGraphIndex;                                                // +0x224
    bool bDisableLightUpdate;                                                // +0x225
    bool bWireframe;                                                         // +0x226
    bool bOpaqueWireframe;                                                   // +0x227
    bool bAlwaysUpdateLights;                                                // +0x228
    BSFogProperty* spFog;                                                             // +0x230
    BSPortalGraph* pBSPortalGraph;                                           // +0x238
    BSTArray<BSShadowLight*, BSTArrayHeapAllocator> lShadowLightAccum;       // +0x240
};

// src: PC_PDB_2019 0x142810020
void ShadowSceneNode::RemoveQueuedLight(const NiPointer<BSLight>& apSSLight)
{
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>* plist = &lLightList;

    if (apSSLight.m_pObject->GetIsShadowLight())
    {
        plist = &lShadowLightList;
        for (BSShadowLight*& pShadowLight : lShadowLightAccum)
        {
            if (pShadowLight == apSSLight.m_pObject)
                pShadowLight = nullptr;
        }
    }
    else if (apSSLight.m_pObject->bAmbientLight)
    {
        plist = &lAmbientLightList;
    }

    if (apSSLight.m_pObject->pPortalGraph == pBSPortalGraph && pBSPortalGraph)
        apSSLight.m_pObject->RemoveFromPortalGraph();

    uint32_t uiIndex = plist->GetIndex(apSSLight);
    if (uiIndex < plist->size)
    {
        plist->Remove(uiIndex, 1);
        apSSLight.m_pObject->RemoveAllObjects();
    }

    if (apSSLight.m_pObject->pLensFlare)
        apSSLight.m_pObject->pLensFlare->ClearTextures();

    if (apSSLight.m_pObject->spLight.m_pObject)
    {
        BSPreCulledObjects::RemoveVisibilityCallBackForObj(apSSLight.m_pObject->spLight.m_pObject);
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->UnregisterDynamicObject(apSSLight.m_pObject->spLight.m_pObject);
    }
}
}   // namespace ns_ShadowSceneNode_RemoveQueuedLight

// @f4 0x142810180  bsshader/ShadowSceneNode.cpp:1221
namespace ns_ShadowSceneNode_RemoveLightsFromObject {
struct BSFadeNode {
    char pad00[8];
    uint32_t m_uiRefCount;      // 08
    char pad0c[0x134];
    char list[8];        // 140
};
uint32_t BSShaderPropertyLightData_GetNumberofLights(void* list);
void BSShaderPropertyLightData_RemoveFromLights(void* list, BSFadeNode* object);

// True when the object's count exceeds the list's (BSShaderPropertyLightData_GetNumberofLights); then updates the list (BSShaderPropertyLightData_RemoveFromLights).
bool ShadowSceneNode_RemoveLightsFromObject(ShadowSceneNode* self, BSFadeNode* apFadeNode)
{
    uint32_t count = apFadeNode->m_uiRefCount;
    bool bret = true;
    if (count <= BSShaderPropertyLightData_GetNumberofLights(apFadeNode->list)) {
        bret = false;
    }
    BSShaderPropertyLightData_RemoveFromLights(apFadeNode->list, apFadeNode);
    return bret;
}
}   // namespace ns_ShadowSceneNode_RemoveLightsFromObject

// @f4 0x1428103c0  bsshader/ShadowSceneNode.cpp:1240
namespace ns_ShadowSceneNode_ProcessQueuedRemovals {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray<T>::iterator: a pointer to the element)
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Destroys every element and frees the block.
    void Clear()
    {
        if (data)
        {
            const uint32_t uiSize = size;
            T* pItem = static_cast<T*>(data);
            for (uint32_t i = 0; i < uiSize; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }
};


// src: PC_PDB_2019 (ShadowSceneNode: the lights queued for removal at 0x1b8 under the lock at 0x1d0, the portal graph at
// 0x238)
class ShadowSceneNode
{
public:
    void ProcessQueuedRemovals() throw();
    void RemoveQueuedLight(const NiPointer<BSLight>& arspLight) throw();

    char cData00[0x1b8];
    BSTArray<NiPointer<BSLight> > lLightQueueRemove;   // 0x1b8
    BSSpinLock SSNLightQueueCrit;                  // 0x1d0
    char cData1d8[0x238 - 0x1d8];
    BSPortalGraph* pBSPortalGraph;                       // 0x238
};

// Removes the lights queued for removal, then lets the portal graph do the same.
// src: PC_PDB_2019 0x1428103c0
void ShadowSceneNode::ProcessQueuedRemovals()
{
    {
        BSAutoLock<BSSpinLock> kLock(SSNLightQueueCrit);
        BSTArray<NiPointer<BSLight> >::iterator it = lLightQueueRemove.begin();
        BSTArray<NiPointer<BSLight> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<NiPointer<BSLight> >::iterator itEnd = lLightQueueRemove.end(); rit != itEnd; ++rit)
        {
            if ((*rit).m_pObject)
                RemoveQueuedLight(*rit);
        }
        lLightQueueRemove.Clear();
    }
    if (pBSPortalGraph)
        pBSPortalGraph->ProcessQueuedRemovals();
}
}   // namespace ns_ShadowSceneNode_ProcessQueuedRemovals

// @f4 0x1428104d0  bsshader/ShadowSceneNode.cpp:1479
namespace ns_ShadowSceneNode_ProcessAllQueuedLights {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
inline void lockScene(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(count, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    lock.owningThread = thread;
    _mm_mfence();
  }
}
inline void unlockScene(BSSpinLock &lock) {
  long depth = lock.lockCount;
  long *count = (long*)&lock.lockCount;
  if (depth - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, depth);
  } else {
    _InterlockedDecrement(count);
  }
}
struct BSLight;
struct SceneItemMethods {
  void (*destruct)(BSLight *);
  void (*deleteThis)(BSLight *);
};
struct BSLight {
  SceneItemMethods *methods;
  long m_uiRefCount;
};
struct NiPointer_BSLight {
  BSLight *m_pObject;
  void release() {
    BSLight *p = m_pObject;
    if (p) {
      long remaining = _InterlockedDecrement(&p->m_uiRefCount);
      if (!remaining)
        p->methods->deleteThis(p);
    }
  }
};
struct SceneItems {
  struct Iterator {
    NiPointer_BSLight *cursor;
    Iterator(NiPointer_BSLight *p) : cursor(p) {}
    NiPointer_BSLight &operator*() const { return *cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  BSTArrayHeapAllocator allocator;
  BSTArrayBase storage;
  NiPointer_BSLight *data() const {
    return static_cast<NiPointer_BSLight *>(allocator.data);
  }
  bool empty() const { return !storage.size; }
  void clearStorage() {
    NiPointer_BSLight *first = data();
    if (first) {
      unsigned count = storage.size;
      if (count) {
        size_t left = count;
        do {
          first->release();
          ++first;
        } while (--left);
      }
      allocator.Deallocate();
      storage.size = 0;
    }
  }
  Iterator end() const { return empty() ? 0 : data() + storage.size; }
  Iterator begin() const { return empty() ? 0 : data(); }
};

struct RenderView;
struct ShadowSceneNode {
  char renderState[0x148];
  unsigned counts[3];
  SceneItems active[3];
  SceneItems lLightQueueAdd, lLightQueueRemove;
  BSSpinLock SSNLightQueueCrit;
  char viewState[0x4d];
  bool bDisableLightUpdate;
  char renderingFlags[0xf2];
  bool bAllowLightRemoveQueues;
};
extern ShadowSceneNode *BSShaderManager_St[5];
extern unsigned BSDFTiledLighting_uiNumLights[], BSDFTiledLighting_uiBuffer;
extern void ShadowSceneNode_AddQueuedLight(ShadowSceneNode *, BSLight *);
extern void ShadowSceneNode_RemoveQueuedLight(ShadowSceneNode *, NiPointer_BSLight &);
extern unsigned ShadowSceneNode_UpdateLightList(ShadowSceneNode *, SceneItems &, RenderView *);
void ShadowSceneNode_ProcessAllQueuedLights(RenderView *apCullingProcess) {
  BSDFTiledLighting_uiNumLights[BSDFTiledLighting_uiBuffer] = 0;
  for (unsigned n = 0; n < 5; ++n) {
    ShadowSceneNode *pass = BSShaderManager_St[n];
    if (!pass)
      continue;
    lockScene(pass->SSNLightQueueCrit);
    {
      auto &&it = pass->lLightQueueAdd.begin();
      auto last = pass->lLightQueueAdd.end();
      for (; it != last; ++it) {
        NiPointer_BSLight &item = *it;
        if (item.m_pObject)
          ShadowSceneNode_AddQueuedLight(pass, item.m_pObject);
      }
    }
    {
      auto &&it = pass->lLightQueueRemove.begin();
      auto last = pass->lLightQueueRemove.end();
      for (; it != last; ++it) {
        NiPointer_BSLight &item = *it;
        if (item.m_pObject)
          ShadowSceneNode_RemoveQueuedLight(pass, item);
      }
    }
    pass->lLightQueueAdd.clearStorage();
    pass->lLightQueueRemove.clearStorage();
    pass->bAllowLightRemoveQueues = true;
    if (!pass->bDisableLightUpdate) {
      pass->counts[0] = ShadowSceneNode_UpdateLightList(pass, pass->active[0], apCullingProcess);
      pass->counts[1] = ShadowSceneNode_UpdateLightList(pass, pass->active[1], apCullingProcess);
      pass->counts[2] = ShadowSceneNode_UpdateLightList(pass, pass->active[2], apCullingProcess);
    }
    unlockScene(pass->SSNLightQueueCrit);
  }
}
}   // namespace ns_ShadowSceneNode_ProcessAllQueuedLights

// @f4 0x142810740  bsshader/ShadowSceneNode.cpp:1503
namespace ns_ShadowSceneNode_RemoveAllLights {

class BSShadowLight {
public:
    uint8_t prefix[0x1B0];
    uint32_t shadowAccumIndex;
};


template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : item(nullptr) {}
    explicit BSTArrayIterator(T* item) : item(item) {}

    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    BSTArrayIterator operator++(int) { return BSTArrayIterator(item++); }

private:
    T* item;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        if (!size)
            return BSTArrayIterator<T>();
        return BSTArrayIterator<T>(static_cast<T*>(this->data));
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }
};

class ShadowSceneNode {
public:
    void RemoveAllLights();
    void RemoveLight(const NiPointer<BSLight>& light);
    void InvalidateShadowAccumFlags();

private:
    uint8_t prefix[0x158];
    BSTArray<NiPointer<BSLight>> lLightList;
    BSTArray<NiPointer<BSLight>> lShadowLightList;
    BSTArray<NiPointer<BSLight>> lAmbientLightList;
    uint8_t otherLightState[0xA0];
    BSTArray<BSShadowLight*> lShadowLightAccum;
};

// src: PC_PDB_2019 0x142810740
void ShadowSceneNode::RemoveAllLights()
{
    for (auto light = lLightList.begin(), end = lLightList.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    for (auto light = lShadowLightList.begin(), end = lShadowLightList.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    for (auto light = lAmbientLightList.begin(), end = lAmbientLightList.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    InvalidateShadowAccumFlags();
}

// src: PC_PDB_2019 0x142811ce0
inline void ShadowSceneNode::InvalidateShadowAccumFlags()
{
    for (auto light = lShadowLightAccum.begin(), end = lShadowLightAccum.end(); light != end; light++) {
        if (*light) {
            (*light)->shadowAccumIndex = 0xFF;
            *light = nullptr;
        }
    }
}
}   // namespace ns_ShadowSceneNode_RemoveAllLights

// @f4 0x142810c00  bsshader/ShadowSceneNode.cpp:2002

inline uint8_t * acc_0x238_2(uint8_t *r) { return *(uint8_t * *)(r + 0x238); }

// src: PC_PDB_2019 0x142810c00
void ShadowSceneNode::UpdateLightHavokCaster(BSLight * apSSLight)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSSLight;
    int64_t *child;
    uint8_t *v2;
    uint32_t v3;
    uint32_t index;

    ((BSLight *)(a1))->RemoveAllObjects();
    index = 0;
    for (v3 = 0; v3 < *(uint16_t *)(self + 0x132); v3 = v3 + 1) {
        child = *(int64_t **)(*(int64_t *)(self + 0x128) + (uint64_t)v3 * 8);
        if (child != (int64_t *)0x0) {
            v2 = (uint8_t *)(*(uint64_t (**)(int64_t *))(*child + 0x20))(child);
            if (v2 != (uint8_t *)0x0) {
                ((BSLight *)(a1))->AddObject((NiAVObject *)(v2), (BSCullingProcess *)((uint8_t *)0x0), false);
            }
        }
    }
    if (*(uint8_t **)(self + 0x238) != (uint8_t *)0x0) {
        v3 = ((BSPortalGraph *)(*(uint8_t **)(self + 0x238)))->GetAlwaysRenderArrayCount();
        if (v3 != 0) {
            do {
                v2 = ((uint8_t *)(((BSPortalGraph *)(*(uint8_t **)(self + 0x238)))->GetAlwaysRenderAt(index)));
                if (v2 != (uint8_t *)0x0) {
                    ((BSLight *)(a1))->AddObject((NiAVObject *)(v2), (BSCullingProcess *)((uint8_t *)0x0), false);
                }
                index = index + 1;
                v3 = ((BSPortalGraph *)(acc_0x238_2((uint8_t *)(self))))->GetAlwaysRenderArrayCount();
            } while (index < v3);
        }
    }
    return;
}

// @f4 0x142810ce0  bsshader/ShadowSceneNode.cpp:2038
namespace ns_ShadowSceneNode_UpdateQueuedDynamicLight {
// Three single-precision components.  src: reasoned name
struct NiPoint3A {
    NiPoint3A() {}
    NiPoint3A(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3A(const NiPoint3A& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

// The effect settings source.  src: reasoned name
struct NiLight {
    char pad00[0xa0];
    NiPoint3A m_kWorld_m_Translate;   // +0xa0
    char padac[0x108 - 0xac];
    uint8_t shadowFlag;      // +0x108
};

// The effect instance updated from the settings.  src: reasoned name
struct BSLight {
    char pad00[0x18];
    uint32_t usFrustumCull;           // +0x18
    char pad1c[0x90 - 0x1c];
    NiPoint3A lightDirection;   // +0x90
    char pad9c[0xb8 - 0x9c];
    NiLight* spLight;  // +0xb8
    char padc0[0x170 - 0xc0];
    uint8_t bPointLight;         // +0x170
    uint8_t bAmbientLight;
    uint8_t bDynamicLight;      // +0x172
};

extern "C" void BSLight_RemoveAllObjects(BSLight* self);
extern "C" void ShadowSceneNode_UpdateQueuedLight(void* owner, BSLight* self);

// Refreshes the effect's lighting from its settings.  src: reasoned name
void ShadowSceneNode_UpdateQueuedDynamicLight(ShadowSceneNode* owner, BSLight* apSSLight)
{
    if (!apSSLight->bPointLight)
        return;
    if (!apSSLight->bDynamicLight)
        return;

    NiLight* plight = apSSLight->spLight;
    if ((plight->shadowFlag & 1) != 0) {
        BSLight_RemoveAllObjects(apSSLight);
        return;
    }

    if (apSSLight->usFrustumCull == 0xff)
        return;

    apSSLight->lightDirection = NiPoint3A(plight->m_kWorld_m_Translate);
    ShadowSceneNode_UpdateQueuedLight(owner, apSSLight);
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedDynamicLight

// @f4 0x142810d50  bsshader/ShadowSceneNode.cpp:2212
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingStart_NiAVObject {
namespace BSStringPool { struct Entry; }
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};
class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};
class NiAVObject : public NiObjectNET {
public:
    bool IsFadeNode() const { return (m_uFlags >> 14) & 1; }
    BSFadeNode* GetFadeNode()
    {
        return IsFadeNode() ? AsFadeNode() : 0;
    }
private:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
};
class ShadowSceneNode {
public:
    static bool UpdateQueuedObjectLightingStart(NiAVObject* object, ShadowSceneNode* scene, bool update, bool queue);
    static bool UpdateQueuedObjectLightingStart(BSFadeNode* fadeNode, const ShadowSceneNode* scene, bool start, bool update, bool queue, bool force);
};

// src: PC_PDB_2019 0x142810d50
bool ShadowSceneNode::UpdateQueuedObjectLightingStart(NiAVObject* apObject, ShadowSceneNode* apSceneNode, bool abActiveLightsOnly, bool abSingleLightList)
{
    if (apObject)
        return UpdateQueuedObjectLightingStart(apObject->GetFadeNode(), apSceneNode, true, abActiveLightsOnly, abSingleLightList, false);
    return true;
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingStart_NiAVObject

// @f4 0x142811510  bsshader/ShadowSceneNode.cpp:2441
namespace ns_ShadowSceneNode_SetCloudSunLight {
namespace BSDeferredDecal {
class BSDFDecal;
}


static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(NiNode) == 0x140, "NiNode layout");

// src: PDB 1.10.155 (NiColor::BLACK)
extern const NiColor NiColor_BLACK;

// src: PDB 1.10.155 (NiLight color accessors)
class NiLight : public NiAVObject {
public:
    void SetAmbientColor(const NiColor& color)
    {
        m_kAmb = color;
    }

    void SetDiffuseColor(const NiColor& color)
    {
        m_kDiff = color;
    }

private:
    NiColor m_kAmb;
    NiColor m_kDiff;
};

// src: PC_PDB_2019 0x141bc2d70
class NiDirectionalLight : public NiLight {
public:
    NiDirectionalLight() throw();  // Q14: No exception cleanup around construction.
    static void* operator new(size_t) throw()
    {
        // Use the allocation size of the full engine class.
        return MemoryManager::Instance().Allocate(0x190, 16, true);
    }

};

// src: PDB 1.10.155 (BSLight virtual functions)
class BSLight : public NiRefObject {
public:
    BSLight() throw();  // Q14: No exception cleanup around construction.
    static void* operator new(size_t) throw()
    {
        // Use the allocation size of the full engine class.
        return MemoryManager::Instance().Allocate(0x190, 16, true);
    }

    virtual ~BSLight();

    virtual void SetLight(NiLight* apLight);
};

// src: PC_PDB_2019 0x142811510
class ShadowSceneNode : public NiNode {
public:
    void SetCloudSunLight(NiDirectionalLight* apLight);

private:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator> DecalList;
    BSNonReentrantSpinLock DecalListLock;
    BSLight* pSunLight;
    BSLight* pCloudSunLight;
};

// src: PC_PDB_2019 0x142811510
void ShadowSceneNode::SetCloudSunLight(NiDirectionalLight* apLight)
{
    BSLight* oldCloudSunLight = pCloudSunLight;
    if (oldCloudSunLight) {
        delete oldCloudSunLight;
        pCloudSunLight = nullptr;
    }

    // Q14: Keep the existing-light branch separate from the fallback.
    if (apLight) {
        pCloudSunLight = new BSLight();
        pCloudSunLight->SetLight(apLight);
        return;
    }

    apLight = new NiDirectionalLight();
    apLight->SetAmbientColor(NiColor_BLACK);
    apLight->SetDiffuseColor(NiColor_BLACK);

    pCloudSunLight = new BSLight();
    pCloudSunLight->SetLight(apLight);
}
}   // namespace ns_ShadowSceneNode_SetCloudSunLight

// @f4 0x142811650  bsshader/ShadowSceneNode.cpp:2469
namespace ns_ShadowSceneNode_SetLocalSunLight {
// src: PC_PDB_2019 0x142811650 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* BSLight_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode* self, uint8_t* apLight)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* allocate;
    uint8_t* r1;
    if ((self->pLocalSunLight != (uint64_t)0)) {
        delete (BSLight *)(self->pLocalSunLight);
        self->pLocalSunLight = nullptr;
    }
    if (((uint64_t)apLight != (uint64_t)0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x190, 0x10, true);
        if (((uint64_t)allocate != (uint64_t)0)) {
            r1 = BSLight_ctor(allocate);
            v0 = r1;
            v1 = r1;
        } else {
            v0 = 0;
            v1 = 0;
        }
        self->pLocalSunLight = reinterpret_cast<BSLight*>(v1);
        ((BSLight *)v1)->SetLight((NiLight *)apLight);
        v2 = v1;
        v3 = apLight;
    } else {
        v2 = 0;
        v3 = 0;
    }
}
}   // namespace ns_ShadowSceneNode_SetLocalSunLight

// @f4 0x142811700  bsshader/ShadowSceneNode.cpp:2490
namespace ns_ShadowSceneNode_GetLight_NiLight {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};


class NiLight;

// src: PC_PDB_2019 (BSLight: its light at 0xb8)
class BSLight
{
public:
    char cLightData[0xb8];
    NiPointer<NiLight> spLight;   // 0xb8
};

// src: PC_PDB_2019 (ShadowSceneNode: the active lights at 0x158, the shadow lights at 0x170)
class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);

    char cNodeData[0x158];
    BSTArray<NiPointer<BSLight> > lLightList;   // 0x158
    BSTArray<NiPointer<BSLight> > lShadowLightList;   // 0x170
};

// The scene's light (active or shadow-casting) for the light; null when it has none.
// src: PC_PDB_2019 0x142811700
BSLight* ShadowSceneNode::GetLight(NiLight* apLight)
{
    for (BSTArray<NiPointer<BSLight> >::const_iterator it = lLightList.begin(), itEnd = lLightList.end(); it != itEnd; ++it)
    {
        BSLight* pLight = *it;
        if (pLight && pLight->spLight == apLight)
            return pLight;
    }
    for (BSTArray<NiPointer<BSLight> >::const_iterator it = lShadowLightList.begin(), itEnd = lShadowLightList.end(); it != itEnd; ++it)
    {
        BSLight* pLight = *it;
        if (pLight && pLight->spLight == apLight)
            return pLight;
    }
    return 0;
}
}   // namespace ns_ShadowSceneNode_GetLight_NiLight

// @f4 0x142811790  bsshader/ShadowSceneNode.cpp:2519
namespace ns_ShadowSceneNode_GetQueuedLight {
class NiLight;  // src: RTTI

struct BSLight  // src: reasoned name for the light record stored in the scene array
{
    std::aligned_storage<0xB8, 8>::type precedingFields;
    NiLight* spLight;
};

struct ShadowSceneNode  // src: reasoned name for the owner of the light array
{
    std::aligned_storage<0x1A0, 8>::type precedingFields;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase lights;

    BSLight* ShadowSceneNode_GetQueuedLight(NiLight* light) const;
};

// src: reasoned as a lookup by the underlying light pointer
BSLight* ShadowSceneNode::ShadowSceneNode_GetQueuedLight(NiLight* apLight) const
{
    BSLight** end = nullptr;
    BSLight** current = nullptr;
    if (lights.size != 0) {
        current = static_cast<BSLight**>(allocator.data);
    }
    if (lights.size != 0) {
        end = static_cast<BSLight**>(allocator.data) + lights.size;
    }

    while (current != end) {
        BSLight* entry = *current;
        if (entry && entry->spLight == apLight) {
            return entry;
        }
        ++current;
    }

    return nullptr;
}
}   // namespace ns_ShadowSceneNode_GetQueuedLight

// @f4 0x1428117e0  bsshader/ShadowSceneNode.cpp:2537
namespace ns_ShadowSceneNode_GetLight_uint {
class BSLight;
// ShadowSceneNode_GetLight_uint: returns entry a_index of the pointer array whose data is at +0x158.
// src: reasoned (name unknown)
struct ShadowSceneNode {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t m_kChildren_m_pBase;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    void**   lLightList_pBuffer;  // 158

    void* ShadowSceneNode_GetLight_uint(uint32_t a_index);
};

void* ShadowSceneNode::ShadowSceneNode_GetLight_uint(uint32_t auiIndex)
{
    return lLightList_pBuffer[auiIndex];
}
}   // namespace ns_ShadowSceneNode_GetLight_uint

// @f4 0x142811800  bsshader/ShadowSceneNode.cpp:2546
namespace ns_ShadowSceneNode_GetShadowLight {
class BSShadowLight;
// ShadowSceneNode_GetShadowLight: returns entry a_index of the pointer array whose data is at +0x170.
// src: reasoned (name unknown)
struct ShadowSceneNode {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t m_kChildren_m_pBase;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t lLightList_pBuffer;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void**   lShadowLightList_pBuffer;  // 170

    void* ShadowSceneNode_GetShadowLight(uint32_t a_index);
};

void* ShadowSceneNode::ShadowSceneNode_GetShadowLight(uint32_t auiIndex)
{
    return lShadowLightList_pBuffer[auiIndex];
}
}   // namespace ns_ShadowSceneNode_GetShadowLight

// @f4 0x142811820  bsshader/ShadowSceneNode.cpp:2555
namespace ns_ShadowSceneNode_GetAmbientLight {
class BSLight;
// ShadowSceneNode_GetAmbientLight: returns entry a_index of the pointer array whose data is at +0x188.
// src: reasoned (name unknown)
struct ShadowSceneNode {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t m_kChildren_m_pBase;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t lLightList_pBuffer;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t lShadowLightList_pBuffer;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    void**   lAmbientLightList_pBuffer;  // 188

    void* ShadowSceneNode_GetAmbientLight(uint32_t a_index);
};

void* ShadowSceneNode::ShadowSceneNode_GetAmbientLight(uint32_t auiIndex)
{
    return lAmbientLightList_pBuffer[auiIndex];
}
}   // namespace ns_ShadowSceneNode_GetAmbientLight

// @f4 0x142811c00  bsshader/ShadowSceneNode.cpp:2671
namespace ns_ShadowSceneNode_GetActiveLightCount {
// ShadowSceneNode::GetActiveLightCount  // src: PDB 1.10.155


struct NiLight;

// A light pointer array: the allocator's block and the element count.
struct LightArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    NiLight** begin() const {
        return base.size == 0 ? 0 : (NiLight**)allocator.data;
    }
    NiLight** end() const {
        return base.size == 0 ? 0 : (NiLight**)allocator.data + base.size;
    }
};

struct NiLight {
    uint8_t pad_00[0x18];
    uint32_t lightType;
    uint8_t pad_1c[0x17c - 0x1c];
    uint8_t disabled;
};

struct ShadowSceneNode {
    uint8_t pad_000[0x158];
    LightArray lLightList;
    uint16_t GetActiveLightCount();
};

uint16_t ShadowSceneNode::GetActiveLightCount()
{
    uint16_t icount = 0;
    NiLight** it = lLightList.begin();
    NiLight** end = lLightList.end();
    while (it != end) {
        NiLight* light = *it;
        if (!light || light->lightType == 0xff || light->disabled != 0) {
            ++it;
            continue;
        }
        ++icount;
        ++it;
    }
    return icount;
}
}   // namespace ns_ShadowSceneNode_GetActiveLightCount

// @f4 0x142811c60  bsshader/ShadowSceneNode.cpp:2691
namespace ns_ShadowSceneNode_SetShadowAccumFlag {
struct ShadowSceneNode {
    char pad00[0x240];
    BSShadowLight** lShadowLightAccum_pBuffer;  // 240
    void SetShadowAccumFlag(BSShadowLight* item, uint32_t first, uint32_t count);
};

// Sets count slots from first to the item, marking the items they held (other than it) unassigned (0xff).
void ShadowSceneNode::SetShadowAccumFlag(BSShadowLight* apLight, uint32_t auiIndex, uint32_t auiCount)
{
    for (uint32_t i = auiIndex; i < auiIndex + auiCount; ++i) {
        BSShadowLight* old = lShadowLightAccum_pBuffer[i];
        if (old && old != apLight) {
            old->uiMaskIndex = 0xFF;
        }
        lShadowLightAccum_pBuffer[i] = apLight;
    }
}
}   // namespace ns_ShadowSceneNode_SetShadowAccumFlag

// @f4 0x142811cc0  bsshader/ShadowSceneNode.cpp:2707
namespace ns_ShadowSceneNode_GetShadowLightForAccumIndex {
class BSShadowLight;
// ShadowSceneNode_GetShadowLightForAccumIndex: returns entry a_index of the pointer array whose data is at +0x240.
// src: reasoned (name unknown)
struct ShadowSceneNode {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t m_kChildren_m_pBase;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t lLightList_pBuffer;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t lShadowLightList_pBuffer;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t lAmbientLightList_pBuffer;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t lLightQueueAdd_pBuffer;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t lLightQueueRemove_pBuffer;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t SSNLightQueueCrit;  // 1D0
    uint64_t DecalList_pBuffer;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t pSunLight;  // 1F8
    uint64_t pCloudSunLight;  // 200
    uint64_t pSunShadowLight;  // 208
    uint64_t pLocalSunLight;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t spFog;  // 230
    uint64_t pBSPortalGraph;  // 238
    void**   lShadowLightAccum_pBuffer;  // 240

    void* ShadowSceneNode_GetShadowLightForAccumIndex(uint32_t a_index);
};

void* ShadowSceneNode::ShadowSceneNode_GetShadowLightForAccumIndex(uint32_t auiAccumIndex)
{
    return lShadowLightAccum_pBuffer[auiAccumIndex];
}
}   // namespace ns_ShadowSceneNode_GetShadowLightForAccumIndex

// @f4 0x142811ce0  bsshader/ShadowSceneNode.cpp:2715
namespace ns_ShadowSceneNode_InvalidateShadowAccumFlags {
class BSShadowLight {
public:
    uint8_t unk000[0x1b0];
    uint32_t uiShadowAccumFlags;  // 1B0
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { T* first = 0; if (size) first = static_cast<T*>(data); return first; }
    T* end() { T* last; if (!size) last = 0; else last = static_cast<T*>(data) + size; return last; }
};

class ShadowSceneNode {
public:
    void InvalidateShadowAccumFlags();

    uint8_t unk000[0x240];
    BSTArray<BSShadowLight*, BSTArrayHeapAllocator> lShadowLightAccum;  // 240
};

// Marks every accumulated shadow light's flags invalid and clears the accumulation slots.
// src: PC_PDB_2019 0x142811ce0
void ShadowSceneNode::InvalidateShadowAccumFlags()
{
    for (BSShadowLight*& light : lShadowLightAccum) {
        if (light) {
            light->uiShadowAccumFlags = 0xff;
            light = 0;
        }
    }
}
}   // namespace ns_ShadowSceneNode_InvalidateShadowAccumFlags

// @f4 0x142811d30  bsshader/ShadowSceneNode.cpp:2732
namespace ns_ShadowSceneNode_GetShadowAccumCount {
class BSShadowLight;

struct BSTArray_BSShadowLight_ptr
{
    BSShadowLight** pBuffer;       // 0x00
    uint32_t iAllocSize;          // 0x08
    uint32_t pad0c;
    uint32_t iSize;              // 0x10

    BSShadowLight** begin() { return iSize == 0 ? 0 : pBuffer; }
    BSShadowLight** end() { return iSize == 0 ? 0 : pBuffer + iSize; }
};

class ShadowSceneNode
{
public:
    unsigned int GetShadowAccumCount();

    char pad00[0x240];
    BSTArray_BSShadowLight_ptr lShadowLightAccum;     // 0x240
};

// src: PC_PDB_2019 0x142811d30
unsigned int ShadowSceneNode::GetShadowAccumCount()
{
    unsigned int uicount = 0;
    BSShadowLight* previous = 0;
    BSShadowLight** it = lShadowLightAccum.begin();
    BSShadowLight** last = lShadowLightAccum.end();
    for (; it != last; ++it)
    {
        BSShadowLight* light = *it;
        if (light && light != previous)
        {
            ++uicount;
            previous = light;
        }
    }
    return uicount;
}
}   // namespace ns_ShadowSceneNode_GetShadowAccumCount

// @f4 0x142811d90  bsshader/ShadowSceneNode.cpp:2754
namespace ns_ShadowSceneNode_IsShadowLightActive {
class NiLight;

class BSShadowLight
{
public:
    char pad00[0xb8];
    NiLight* pLight;        // 0xb8
};

struct BSTArray_BSShadowLight_ptr
{
    BSShadowLight** pBuffer;       // 0x00
    uint32_t iAllocSize;          // 0x08
    uint32_t pad0c;
    uint32_t iSize;              // 0x10

    BSShadowLight** begin() { return iSize == 0 ? 0 : pBuffer; }
    BSShadowLight** end() { return iSize == 0 ? 0 : pBuffer + iSize; }
};

class ShadowSceneNode
{
public:
    bool IsShadowLightActive(NiLight* apLight);

    char pad00[0x240];
    BSTArray_BSShadowLight_ptr lShadowLightAccum;   // 0x240
};

// src: PC_PDB_2019 0x142811d90
bool ShadowSceneNode::IsShadowLightActive(NiLight* apLight)
{
    BSShadowLight** it = lShadowLightAccum.begin();
    BSShadowLight** last = lShadowLightAccum.end();
    for (; it != last; ++it)
    {
        BSShadowLight* light = *it;
        if (light && light->pLight == apLight)
            return true;
    }
    return false;
}
}   // namespace ns_ShadowSceneNode_IsShadowLightActive

// @f4 0x142811de0  bsshader/ShadowSceneNode.cpp:2660
// Reasoned: does the work only when given an object.
struct ShadowSceneNode_FindAndCullLight_Owner
{
    void ShadowSceneNode_FindAndCullLightRecurse(void* object);
    void ShadowSceneNode_FindAndCullLight(void* apNode);
};

void ShadowSceneNode_FindAndCullLight_Owner::ShadowSceneNode_FindAndCullLight(void* apNode)
{
    if (apNode)
        ShadowSceneNode_FindAndCullLightRecurse(apNode);
}

// @f4 0x142811e00  bsshader/ShadowSceneNode.cpp:2777
// Does nothing (an empty override or callback).
void ShadowSceneNode_EnableTestLight()
{
}

// @f4 0x142811e10  bsshader/ShadowSceneNode.cpp:2914
void ShadowSceneNode_ClearVisibilityData(ShadowSceneNode* self)
{
    self->pBSPortalGraph = nullptr;
}

// @f4 0x1428126c0  bsshader/ShadowSceneNode.cpp:3295
namespace ns_ShadowSceneNode_BuildSharedCompoundFrustum {
// src: PC_PDB_2019 0x1428126c0

class BSPortalGraphEntry;
class BSCullingProcess;

extern __declspec(thread) int32_t etMemContextS;

struct ThreadGuard {
    int32_t oldValue;
    ThreadGuard() : oldValue(etMemContextS) { etMemContextS = 30; }
    ~ThreadGuard() { etMemContextS = oldValue; }
};

extern "C" {
BSCompoundFrustum* BSPortalGraphEntry_GetVisibilityFromMap(void* apObject, const void* apKey);
void BSPortalGraphEntry_AddVisibilityToMap(void* apObject, void* apKey, BSCompoundFrustum* apFrustum);
BSCompoundFrustum* BSCompoundFrustum_Allocate();
void BSCompoundFrustum_SetCamera(BSCompoundFrustum* apFrustum, const NiCamera* apCamera);
void BSCompoundFrustum_StartGroupUnion(BSCompoundFrustum* apFrustum);
void BSCompoundFrustum_AddCompoundFrustum(BSCompoundFrustum* apFrustum, const BSCompoundFrustum* apOther);
void BSCompoundFrustum_EndGroup(BSCompoundFrustum* apFrustum);
void BSCompoundFrustum_RemoveEmptyGroups(BSCompoundFrustum* apFrustum);
void BSCompoundFrustum_PrethreadOpList(BSCompoundFrustum* apFrustum);
}


class BSPortalGraphEntry {
public:
    char base[0x68];
    BSCompoundFrustum kCompoundFrustum;
    bool bVisibleUnboundSpace;
    char tail[0x7];
};

class BSCullingProcess {
public:
    char base[0x18];
    NiCamera* m_pkCamera;
    char gap[0x130];
    BSPortalGraphEntry* pPortalGraphEntry;
};


class ShadowSceneNode {
public:
    BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal);
};

BSCompoundFrustum* ShadowSceneNode::BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal)
{
    ThreadGuard guard;

    BSPortalGraphEntry* pportalgraphentry = apCullingProcess->pPortalGraphEntry;
    NiCamera* pcamera = apCullingProcess->m_pkCamera;

    BSCompoundFrustum* shared = BSPortalGraphEntry_GetVisibilityFromMap(pportalgraphentry, apPortal->spSharedGeometry);
    if (shared) {
        BSCompoundFrustum_SetCamera(shared, apCullingProcess->m_pkCamera);
    } else {
        shared = BSCompoundFrustum_Allocate();
        BSCompoundFrustum_SetCamera(shared, apCullingProcess->m_pkCamera);
        BSPortalGraphEntry_AddVisibilityToMap(pportalgraphentry, apPortal->spSharedGeometry, shared);
    }

    BSMultiBoundRoom* pleft = apPortal->pMultiBoundRoom[0];
    BSMultiBoundRoom* pright = apPortal->pMultiBoundRoom[1];
    BSCompoundFrustum* pleftcf = pleft ? BSPortalGraphEntry_GetVisibilityFromMap(pportalgraphentry, pleft) : &pportalgraphentry->kCompoundFrustum;
    BSCompoundFrustum* prightcf = pright ? BSPortalGraphEntry_GetVisibilityFromMap(pportalgraphentry, pright) : &pportalgraphentry->kCompoundFrustum;

    bool bleftv = pleft ? (pleftcf != nullptr) : pportalgraphentry->bVisibleUnboundSpace;
    bool brightv = pright ? (prightcf != nullptr) : pportalgraphentry->bVisibleUnboundSpace;
    bool bleftcf = pleft ? (bleftv && pleftcf->iFreeOp != 0) : (pportalgraphentry->kCompoundFrustum.iFreeOp == 0);
    bool brightcf = pright ? (brightv && prightcf->iFreeOp != 0) : (pportalgraphentry->kCompoundFrustum.iFreeOp == 0);

    BSCompoundFrustum_SetCamera(shared, pcamera);

    if ((!bleftv || pleftcf->iFreeOp != 0) && (!brightv || prightcf->iFreeOp != 0)) {
        if (bleftcf) {
            if (!brightcf) {
                BSCompoundFrustum_AddCompoundFrustum(shared, pleftcf);
            } else {
                BSCompoundFrustum_StartGroupUnion(shared);
                BSCompoundFrustum_AddCompoundFrustum(shared, pleftcf);
                BSCompoundFrustum_AddCompoundFrustum(shared, prightcf);
                BSCompoundFrustum_EndGroup(shared);
            }
        } else if (brightcf) {
            BSCompoundFrustum_AddCompoundFrustum(shared, prightcf);
        }
        BSCompoundFrustum_RemoveEmptyGroups(shared);
        BSCompoundFrustum_PrethreadOpList(shared);
    }

    return shared;
}
}   // namespace ns_ShadowSceneNode_BuildSharedCompoundFrustum

// @f4 0x142812a10  bsshader/ShadowSceneNode.cpp:3468
extern float BSShaderManager_St_fTimerValues_4;
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(void* context, void* value);

// Runs ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape on the inner object's value and resets the scale from the global at 0x146721ba8.
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(void* context, BSMultiBoundNode* apMultibound)
{
    ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(context, apMultibound->spMultiBound->spShape);
    apMultibound->fLastAccumTime = BSShaderManager_St_fTimerValues_4;
}

// @f4 0x142812a50  bsshader/ShadowSceneNode.cpp:3402
namespace ns_ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape {
// src: PC_PDB_2019 0x142812a50

class NiCullingProcess
{
public:
    char pad00[0x3c];
    NiFrustum m_kFrustum;              // 0x3c
    char pad58[0x9c - 0x58];
    unsigned int m_uiActivePlanes;     // 0x9c
};

class BSCullingProcess : public NiCullingProcess
{
public:
    char padA0[0x158 - 0xa0];
    int kCullMode;                     // 0x158
};

class BSOcclusionShape
{
public:
    char pad00[0x50];
    int kCullResult;                         // 0x50
};

template <class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T> class NiTPointerList
{
public:
    void* vtable;
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;

    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& kPos) const
    {
        T& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }
};

class BSPortalGraph
{
public:
    char pad00[0x8];
    NiTPointerList<BSOcclusionShape*> kOccluders; // 0x8 (head at 0x10)
};

class BSMultiBoundShape
{
public:
    virtual void Unk00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void Unk03();
    virtual void Unk04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void QType(); virtual void QMultiBoundRadius(); virtual void Unk42(); virtual void Unk43();
    virtual bool WithinFrustum(NiFrustum* pkFrustum);    // 0x160

    char pad08[0x10 - 0x8];
    int kCullResult;                   // 0x10

    bool VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder);
};

class ShadowSceneNode
{
public:
    char pad00[0x238];
    BSPortalGraph* pBSPortalGraph;     // 0x238

    void UpdateMultiboundVisibility(BSMultiBoundShape* apMultiboundShape, NiPoint3 const& akViewPoint, BSCullingProcess& akCuller);
};

void ShadowSceneNode::UpdateMultiboundVisibility(BSMultiBoundShape* apMultiboundShape, NiPoint3 const& akViewPoint, BSCullingProcess& akCuller)
{
    int kresult = apMultiboundShape->kCullResult;
    bool bForceVisible = akCuller.kCullMode == ::BSCullingProcess::BSCP_CULL_ALLPASS || akCuller.kCullMode == ::BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS;
    if (bForceVisible)
    {
        kresult = 1;
    }
    else if (kresult == 0)
    {
        unsigned int uiActivePlanes = akCuller.m_uiActivePlanes;
        bool bshapewithinfrustum = apMultiboundShape->WithinFrustum(&akCuller.m_kFrustum);
        kresult = bshapewithinfrustum ? 1 : 2;
        if (bshapewithinfrustum && pBSPortalGraph)
        {
            kresult = 1;
            NiTListItem<BSOcclusionShape*>* kiter = pBSPortalGraph->kOccluders.GetHeadPos();
            while (kiter)
            {
                BSOcclusionShape* poccluder = pBSPortalGraph->kOccluders.GetNext(kiter);
                if (poccluder && poccluder->kCullResult == 1
                    && !apMultiboundShape->VisibleAgainstActiveOccluders(akViewPoint, akCuller, poccluder))
                {
                    kresult = 2;
                    break;
                }
            }
        }
        akCuller.m_uiActivePlanes = uiActivePlanes;
    }
    apMultiboundShape->kCullResult = kresult;
}
}   // namespace ns_ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape

// @f4 0x142813310  bsshader/ShadowSceneNode.cpp:4168
namespace ns_ShadowSceneNode_SetPortalGraph {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (count == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  T *operator->() const { return ptr; }
};
template <class T> struct ArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit ArrayIterator(T *p) throw() : current(p) {}
  T &operator*() const { return *current; }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *elements() const { return static_cast<T *>(data); }
  T *begin() const {
    T *p = 0;
    if (size)
      p = elements();
    return p;
  }
  T *end() const {
    T *p;
    if (!size)
      p = 0;
    else
      p = elements() + size;
    return p;
  }
  void clear(bool release) {
    T *p = elements();
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        p[i].~T();
      if (release)
        Deallocate();
      size = 0;
    }
  }
  __forceinline void remove(const T &value) {
    unsigned index = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && index == ~0u; ++i) {
      if (elements()[i] == value)
        index = i;
    }
    if (index != ~0u) {
      if (size == 1)
        clear(false);
      else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
        --size;
      }
    }
  }
};
class BSPortal;
class BSMultiBoundRoom;
class BSLight;
template <class T> struct ListNode {
  ListNode *next;
  ListNode *prev;
  T value;
};
class BSPointerAllocator {
public:
  unsigned count;
  void Deallocate(void *);
};
template <class T> class NiTPointerList {
public:
  ListNode<T> *head;
  ListNode<T> *tail;
  BSPointerAllocator allocator;
  T &getNext(ListNode<T> *&it) const {
    T &value = it->value;
    it = it->next;
    return value;
  }
  void clear() {
    ListNode<T> *node = head;
    while (node) {
      ListNode<T> *old = node;
      node = node->next;
      old->value = 0;
      allocator.Deallocate(old);
    }
    allocator.count = 0;
    head = 0;
    tail = 0;
  }
};
class BSMultiBoundRoom : public NiRefObject {
public:
  char nodeState[0x140];
  NiTPointerList<BSPortal *> kPortalList;
  char otherLists[48];
  BSTArray<BSLight *> kLights;
};
class BSPortalSharedNode {
public:
  char nodeState[0x140];
  BSTArray<BSLight *> kLights;
};
class BSPortal {
public:
  char portalState[0x140];
  BSPortalSharedNode *spSharedGeometry;
};
class BSLight : public NiRefObject {
public:
  char lightState[0xe0];
  BSTArray<BSMultiBoundRoom *> kMultiboundRooms;
  BSTArray<BSPortal *> kPortals;
};
class BSPortalGraph {
public:
  char refState[16];
  NiTPointerList<void *> lOccluderList;
  NiTPointerList<BSPortal *> lPortalList;
  BSTArray<NiPointer<BSMultiBoundRoom>> lMultiBoundRoomList;
  void ProcessQueue();
};
template <class T> struct PointerIterator {
  T *current;
  explicit PointerIterator(T *first) : current(first) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const PointerIterator &other) const {
    return current != other.current;
  }
};
class ShadowSceneNode {
public:
  char nodeState[0x1a0];
  BSTArray<NiPointer<BSLight>> lLightQueueAdd, lLightQueueRemove;
  BSSpinLock SSNLightQueueCrit;
  char lightingState[0x60];
  BSPortalGraph *pBSPortalGraph;
  char viewState[0xd8];
  bool bAllowLightRemoveQueues;
  void RemoveAllLights();
  void ProcessQueuedLights(BSCullingProcess *);
  void ProcessQueuedRemovals();
  void SetPortalGraph(BSPortalGraph *apBSPortalGraph);
};
// src: PC_PDB_2019 0x142813310
void ShadowSceneNode::SetPortalGraph(BSPortalGraph *apBSPortalGraph) {
  if (apBSPortalGraph != pBSPortalGraph) {
    SSNLightQueueCrit.Lock();
    bAllowLightRemoveQueues = false;
    lLightQueueAdd.clear(false);
    lLightQueueRemove.clear(false);
    if (pBSPortalGraph) {
      const BSTArray<NiPointer<BSMultiBoundRoom>> &rooms =
          pBSPortalGraph->lMultiBoundRoomList;
      PointerIterator<NiPointer<BSMultiBoundRoom>> cursor(rooms.begin()),
          end(rooms.end());
      for (; cursor != end; ++cursor) {
        NiPointer<BSMultiBoundRoom> &room = *cursor;
        if (!room.ptr)
          continue;
        {
          const BSTArray<BSLight *> &lights = room->kLights;
          ArrayIterator<BSLight *> first(lights.begin()), last(lights.end());
          for (; first != last; ++first) {
            BSLight *light = *first;
            light->kMultiboundRooms.remove(room.ptr);
          }
        }
        room->kLights.clear(true);
        ListNode<BSPortal *> *it = room->kPortalList.head;
        while (it) {
          BSPortal *portal = room->kPortalList.getNext(it);
          if (portal) {
            {
              const BSTArray<BSLight *> &lights =
                  portal->spSharedGeometry->kLights;
              ArrayIterator<BSLight *> first(lights.begin()),
                  last(lights.end());
              for (; first != last; ++first) {
                BSLight *light = *first;
                light->kPortals.remove(portal);
              }
            }
            portal->spSharedGeometry->kLights.clear(true);
          }
        }
      }
      pBSPortalGraph->lOccluderList.clear();
    }
    bAllowLightRemoveQueues = true;
    SSNLightQueueCrit.Unlock();
    RemoveAllLights();
    ProcessQueuedLights(0);
    ProcessQueuedRemovals();
    if (apBSPortalGraph)
      apBSPortalGraph->ProcessQueue();
  }
  pBSPortalGraph = apBSPortalGraph;
}
}   // namespace ns_ShadowSceneNode_SetPortalGraph

// @f4 0x142813780  bsshader/ShadowSceneNode.cpp:986
namespace ns_ShadowSceneNode_RemoveQueuedObject {


class NiAVObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual NiNode* IsNode();           // 0x20
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();   // 0x30

    bool IsFadeEnabled() const { return (m_uFlags >> 14) & 1; }

    char pad08[0x108 - 0x8];
    uint64_t m_uFlags;                  // 0x108
};

class ShadowSceneNode
{
protected:
    void RemoveObjectRecurse(NiNode* apNode) throw();
    void RemoveQueuedObject(NiAVObject* apObject) throw();
};

// src: PC_PDB_2019 0x142813780
void ShadowSceneNode::RemoveQueuedObject(NiAVObject* apObject) throw()
{
    if (apObject->IsFadeEnabled())
    {
        BSFadeNode* pfn = apObject->IsFadeNode();
        if (pfn)
        {
            pfn->kLightData.RemoveFromLights(pfn);
            return;
        }
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
        RemoveObjectRecurse(pnode);
}
}   // namespace ns_ShadowSceneNode_RemoveQueuedObject

// @f4 0x1428137f0  bsshader/ShadowSceneNode.cpp:1012
namespace ns_ShadowSceneNode_RemoveObjectRecurse {
// ShadowSceneNode::RemoveObjectRecurse  // src: PDB 1.10.155
// Walks a scene graph subtree: fade nodes hand their light data to the
// removal routine, plain nodes recurse into their children.

struct NiAVObject;
struct BSFadeNode;
struct ShadowSceneNode;

struct /*VFT*/ NiAVObject_vtbl
{
    void (__fastcall *dtr)(NiAVObject *apThis);
    void (__fastcall *DeleteThis)(NiAVObject *apThis);
    const void *(__fastcall *GetRTTI)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsNode)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsNode_2)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsSwitchNode)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsFadeNode)(NiAVObject *apThis);
}; // src: PDB 1.10.155

struct NiPointer_NiAVObject
{
    NiAVObject *m_pObject;
}; // src: PDB 1.10.155

struct NiAVObject
{
    NiAVObject_vtbl *m_pVtbl;              // 0x000
    char cPad008[0x100];                   // 0x008
    uint64_t uiFlags;                      // 0x108
    char cPad110[0x18];                    // 0x110
    NiPointer_NiAVObject *m_pChildrenBase;  // 0x128
    uint16_t m_usMaxSize;                  // 0x130
    uint16_t m_usSize;                     // 0x132
    uint16_t m_usESize;                    // 0x134
    uint16_t m_usGrowBy;                   // 0x136
}; // src: PDB 1.10.155

struct NiNode : NiAVObject
{
    uint32_t DirtyState;    // 0x138
    float fMeshLODFadeAmount; // 0x13c
}; // src: PDB 1.10.155

struct BSTArrayBSLight : BSTArrayHeapAllocator, BSTArrayBase
{
}; // src: PDB 1.10.155

struct __declspec(align(8)) BSShaderPropertyLightData
{
    uint32_t uiLightListFence;   // 0x00
    uint32_t uiShadowAccumFlags; // 0x04
    uint32_t uiLightListChanged; // 0x08
    BSTArrayBSLight *lLightList_pBuffer;  // 0x0c
}; // src: PDB 1.10.155

struct BSFadeNode : NiNode
{
    BSShaderPropertyLightData kLightData; // 0x140
}; // src: PDB 1.10.155

struct ShadowSceneNode
{
    void RemoveObjectRecurse(BSFadeNode *apNode);
}; // src: PDB 1.10.155

void BSShaderPropertyLightData_RemoveFromLights(BSShaderPropertyLightData *apLightData, NiAVObject *apNode);

void ShadowSceneNode::RemoveObjectRecurse(BSFadeNode *apNode)
{
    bool bFadeCandidate = ((apNode->uiFlags >> 14) & 1) != 0;
    if (bFadeCandidate && apNode->m_pVtbl->IsFadeNode(apNode) != nullptr)
    {
        BSShaderPropertyLightData_RemoveFromLights(&apNode->kLightData, apNode);
        return;
    }

    for (uint32_t i = 0; i < apNode->m_usSize; ++i)
    {
        NiAVObject *child = apNode->m_pChildrenBase[i].m_pObject;
        if (child != nullptr)
        {
            NiAVObject *node = child->m_pVtbl->IsNode_2(child);
            if (node != nullptr)
                RemoveObjectRecurse((BSFadeNode *)node);
        }
    }
}
}   // namespace ns_ShadowSceneNode_RemoveObjectRecurse

// @f4 0x1428138a0  bsshader/ShadowSceneNode.cpp:2628
namespace ns_ShadowSceneNode_FindAndCullLightRecurse {
class NiNode;
class NiLight;

class NiObject {
public:
    virtual ~NiObject();
    virtual void o1(); virtual void o2(); virtual void o3();
    virtual NiNode* GetAsNiNode();      // 0x20
    virtual void o5(); virtual void o6(); virtual void o7(); virtual void o8(); virtual void o9(); virtual void o10(); virtual void o11(); virtual void o12(); virtual void o13(); virtual void o14(); virtual void o15(); virtual void o16(); virtual void o17(); virtual void o18(); virtual void o19();
    virtual NiLight* GetAsNiLight();    // 0xa0
};

class NiAVObject : public NiObject {
public:
    char pad08[0x120];
};

class NiLight : public NiAVObject {
public:
    virtual void l21(); virtual void l22(); virtual void l23(); virtual void l24(); virtual void l25(); virtual void l26(); virtual void l27(); virtual void l28(); virtual void l29(); virtual void l30(); virtual void l31(); virtual void l32(); virtual void l33(); virtual void l34(); virtual void l35(); virtual void l36(); virtual void l37(); virtual void l38(); virtual void l39(); virtual void l40(); virtual void l41(); virtual void l42(); virtual void l43(); virtual void l44();
    virtual void SetCulled(bool abCull);   // 0x168
};

class NiNode : public NiAVObject {
public:
    NiAVObject** m_kChildren_m_pBase;       // 0x128
    uint16_t m_kChildren_m_usMaxSize;      // 0x130
    uint16_t m_usSize;          // 0x132
};

class ShadowSceneNode : public NiNode {
public:
    void RemoveLight(NiLight* apLight);
    void FindAndCullLightRecurse(NiNode* apNode, bool abCull, bool abRemove);
};

// src: PC_PDB_2019 0x1428138a0
void ShadowSceneNode::FindAndCullLightRecurse(NiNode* apNode, bool abCull, bool abRemove)
{
    uint32_t uichildren = apNode->m_usSize;
    for (uint32_t i = 0; i < uichildren; ++i)
    {
        NiAVObject* pavobj = apNode->m_kChildren_m_pBase[i];
        if (pavobj)
        {
            NiLight* pchlight = pavobj->GetAsNiLight();
            if (pchlight)
            {
                pchlight->SetCulled(abCull);
                if (abRemove)
                    RemoveLight(pchlight);
            }
            else
            {
                NiNode* pchnode = pavobj->GetAsNiNode();
                if (pchnode)
                    FindAndCullLightRecurse(pchnode, abCull, abRemove);
            }
        }
    }
}
}   // namespace ns_ShadowSceneNode_FindAndCullLightRecurse

// @f4 0x142813990  bsshader/ShadowSceneNode.cpp:1327
namespace ns_ShadowSceneNode_UpdateLightList {
struct __declspec(align(16)) Vector4 {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
extern const Vector4 xmm_3f800000000000000000000000000000;
struct Axis3 {
  float x, y, z;
  Axis3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct DirectX_XMMATRIX {
  Vector4 r[4];
  void fromAxes(const Axis3 &axis0, const Axis3 &axis1, const Axis3 &axis2) {
    r[0].set(axis2.x, axis1.x, axis0.x, 0.f);
    r[1].set(axis2.y, axis1.y, axis0.y, 0.f);
    r[2].set(axis2.z, axis1.z, axis0.z, 0.f);
    _mm_store_ps(&r[3].x, _mm_load_ps(&xmm_3f800000000000000000000000000000.x));
  }
};
struct NiCamera {
  char sceneState[0x70];
  Vector4 m_kWorld_m_Rotate[3];
  Vector4 translation;
};
struct BSCullingProcess {
  char viewState[0x18];
  NiCamera *m_pkCamera;
};
struct RenderItem;
struct RenderItems;
struct ItemIterator {
  RenderItem **slot;
  ItemIterator(RenderItem **entry) : slot(entry) {}
  ItemIterator(const RenderItems &a, unsigned index);
  ~ItemIterator() {}
  bool operator!=(const ItemIterator &rhs) const { return slot != rhs.slot; }
  ItemIterator &operator++() {
    ++slot;
    return *this;
  }
};
struct RenderItems {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  RenderItem **data() const { return static_cast<RenderItem **>(storage.data); }
  void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove(unsigned index, unsigned amount);
};

inline ItemIterator::ItemIterator(const RenderItems &a, unsigned index) {
  if (a.count.size == 0)
    slot = 0;
  else
    slot = a.data() + index;
}
struct ShadowSceneNode {
  char passState[0x158];
  RenderItems lLightList;
  char passFlags[0x224 - 0x158 - sizeof(RenderItems)];
  bool cSceneGraphIndex;
    unsigned UpdateLightList(RenderItems &items, BSCullingProcess *view);
};
struct RenderContext {
  ShadowSceneNode *__this;
  BSCullingProcess **apCullingProcess;
  unsigned *uivisible;
  bool *baddtiled;
  unsigned *uicurlights;
  unsigned *uimaxlights;
  Vector4 *kposadjust;
  Vector4 *viewmatrix;
  int ShadowSceneNode_lambda_024759aa_operator_call(RenderItem **item, bool &remove);
};
extern unsigned iTiledLightingMinLights_uValue_str;
extern bool bComputeShaderDeferredTiledLighting_uValue_str;

extern void DrawWorld_SetDoTiledLighting(bool);

unsigned ShadowSceneNode::UpdateLightList(RenderItems &items, BSCullingProcess *apCullingProcess) {
  unsigned uivisible = 0;
  bool baddtiled;
  Vector4 kposadjust;
  DirectX_XMMATRIX viewmatrix;
  if (apCullingProcess) {
    _mm_store_ps(&kposadjust.x, _mm_load_ps(&apCullingProcess->m_pkCamera->translation.x));
    const Vector4 *pcam = apCullingProcess->m_pkCamera->m_kWorld_m_Rotate;
    viewmatrix.fromAxes(Axis3(pcam[0].x, pcam[0].y, pcam[0].z),
                    Axis3(pcam[1].x, pcam[1].y, pcam[1].z),
                    Axis3(pcam[2].x, pcam[2].y, pcam[2].z));
  }
  unsigned uiminlightsfortiled = iTiledLightingMinLights_uValue_str;
  bool bvalidtiled = &items == &lLightList && !cSceneGraphIndex;
  baddtiled = bComputeShaderDeferredTiledLighting_uValue_str && items.count.size >= uiminlightsfortiled && bvalidtiled;
  unsigned uicurlights = 0, uimaxlights = 625;
  RenderContext context = {this,       &apCullingProcess,    &uivisible,      &baddtiled,
                           &uicurlights, &uimaxlights, &kposadjust, viewmatrix.r};
  ItemIterator it(!items.count.size ? 0 : items.data());
  int status = 1;
  for (; it != ItemIterator(items, items.count.size) && status == 1;) {
    bool remove = false;
    status = context.ShadowSceneNode_lambda_024759aa_operator_call(it.slot, remove);
    if (remove) {
      unsigned index = unsigned(it.slot - items.data());
      items.BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove(index, 1);
      it = ItemIterator(!items.count.size ? 0 : items.data() + index);
    } else {
      ++it;
    }
  }
  if (bvalidtiled)
    DrawWorld_SetDoTiledLighting(baddtiled && uicurlights >= uiminlightsfortiled);
  return uivisible;
}
}   // namespace ns_ShadowSceneNode_UpdateLightList

// @f4 0x142813ce0  bsshader/ShadowSceneNode.cpp:1388
namespace ns_ShadowSceneNode_lambda_024759aa_operator_call {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class NiColor {
public:
  float r, g, b;
  NiColor Linearize() const {
    NiColor result;
    result.r = powf(r, 2.2f);
    result.g = powf(g, 2.2f);
    result.b = powf(b, 2.2f);
    return result;
  }
  NiColor() {}
  NiColor operator*(float scale) const {
    NiColor result = *this;
    result *= scale;
    return result;
  }
  NiColor &operator*=(float scale) {
    r *= scale;
    g *= scale;
    b *= scale;
    return *this;
  }
};
class NiAVObject {
public:
  void *virtualTable;
  unsigned m_uiRefCount;
  char sceneState[0xa0 - 12];
  __m128 worldPosition;
  char objectState[0x120 - 0xb0];
};
class NiLight : public NiAVObject {
public:
  NiColor m_kAmb, m_kDiff, m_kSpec;
  float m_fDimmer;
  float GetDimmer() const { return m_fDimmer; }
  const NiColor &GetDiffuseColor() const { return m_kDiff; }

  char renderState[0x170 - 0x148];
};
class NiPointLight : public NiLight {
public:
  float m_fAtten0, m_fAtten1, m_fAtten2;
};
class BSLight;
struct LightMethods {
  void *lightMethods[3];
  bool (*GetIsShadowLight)(const BSLight *);
};
class NiTexture;
class BSLight {
public:
  LightMethods *methods;
  char lightState[8];
  float fLODDimmer;
  float GetLODDimmer() const { return fLODDimmer; }
  bool GetIgnoreRoughness() const { return bIgnoreRoughness; }
  bool GetIgnoreRim() const { return bIgnoreRim; }
  bool GetAttenuationOnly() const { return bAttenuationOnly; }
  bool GetSpecular() const { return bSpecular; }
  float fLuminance;
  unsigned usFrustumCull;
  char renderState[0xb8 - 0x1c];
  NiLight *spLight;
  char sceneState[0x138 - 0xc0];
  BSPortalGraph* pPortalGraph;
  char portalState[0x158 - 0x140];
  NiTexture* spGoboTexture;
  char runtimeState[0x172 - 0x160];
  bool bDynamicLight;
  char flags[5];
  bool bSpecular, bAttenuationOnly, bIgnoreRoughness, bIgnoreRim;
  unsigned shadowFlags, kShape;
};
extern void ShadowSceneNode_UpdateQueuedDynamicLight(ShadowSceneNode *, BSLight *);
extern unsigned BSLight_TestFrustumCull(BSLight *, NiCullingProcess &);
extern void BSDFTiledLighting_AddLight(unsigned, const NiPoint3 &, float, const NiColor &,
                          const NiPoint3 &, bool, bool, bool, bool);
extern void BSLight_RemoveFromPortalGraph(BSLight *);
extern void BSPreCulledObjects_RemoveVisibilityCallBackForObj(NiAVObject *);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void *, NiAVObject *);
extern void *BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
struct ViewTransform {
  __m128 rows[4];
  NiPoint3 project(__m128 point) const {
    __m128 result = _mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(point, point, 0), rows[0]),
        _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), rows[1]),
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), rows[2]),
                       rows[3])));
    result = _mm_div_ps(result, _mm_shuffle_ps(result, result, 0xff));
    return NiPoint3(result.m128_f32[0], result.m128_f32[1], result.m128_f32[2]);
  }
};

struct UpdateLightListVisitor {
  ShadowSceneNode *__this;
  NiCullingProcess *&apCullingProcess;
  unsigned &uivisible;
  const bool &baddtiled;
  unsigned &uicurlights;
  const unsigned &uimaxlights;
  const __m128 &kposadjust;
  const ViewTransform &viewmatrix;
  unsigned operator()(BSLight *const &pscenelight, bool &abRemove) const;
};
// ShadowSceneNode::UpdateLightList,
// <lambda_024759aa3974c863099415bbd0383369>::operator(). src: PC_PDB_2019
// 0x142813ce0
unsigned UpdateLightListVisitor::operator()(BSLight *const &pscenelight,
                                            bool &abRemove) const {
  if (pscenelight) {
    NiAVObject *source = pscenelight->spLight;
    if (!source || source->m_uiRefCount == 1) {
      if (pscenelight->pPortalGraph == __this->pBSPortalGraph &&
          __this->pBSPortalGraph)
        BSLight_RemoveFromPortalGraph(pscenelight);
      if (source) {
        BSPreCulledObjects_RemoveVisibilityCallBackForObj(source);
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, source);
      }
      abRemove = true;
    } else {
      if (pscenelight->bDynamicLight)
        ShadowSceneNode_UpdateQueuedDynamicLight(__this, pscenelight);
      if (apCullingProcess && BSLight_TestFrustumCull(pscenelight, *apCullingProcess) != 255) {
        ++uivisible;
        if (baddtiled && uicurlights < uimaxlights &&
            !pscenelight->methods->GetIsShadowLight(pscenelight) &&
            pscenelight->kShape == 2 && !pscenelight->spGoboTexture) {
          NiPointLight *pptlight =
              static_cast<NiPointLight *>(pscenelight->spLight);
          NiPoint3 katt(pptlight->m_fAtten0, pptlight->m_fAtten1, pptlight->m_fAtten2);
          NiPoint3 pos = viewmatrix.project(_mm_sub_ps(pptlight->worldPosition, kposadjust));

          BSDFTiledLighting_AddLight(0, pos, pptlight->m_kSpec.r,
                        pptlight->GetDiffuseColor().Linearize() *
                            pscenelight->GetLODDimmer() * pptlight->GetDimmer(),
                        katt, pscenelight->GetIgnoreRoughness(),
                        pscenelight->GetIgnoreRim(),
                        pscenelight->GetAttenuationOnly(),
                        pscenelight->GetSpecular());
          pscenelight->usFrustumCull = 254;
          ++uicurlights;
        }
      }
    }
  }
  return 1;
}
}   // namespace ns_ShadowSceneNode_lambda_024759aa_operator_call

// @f4 0x142814010  bsshader/ShadowSceneNode.cpp:1537
// src: PC_PDB_2019 0x142814010 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

void AddToAccumArray(uint64_t apAccumA, uint64_t apNode)
{
    uint64_t l18[2];
    uint32_t t0;
    uint32_t addUninitialized;
    t0 = *(uint32_t*)((uint8_t*)(uint8_t*)apAccumA + 0x8);
    *(uint64_t*)((uint8_t*)l18 + 0x8) = apAccumA;
    *(uint64_t*)(l18) = (uint64_t)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    addUninitialized = BSTArrayBase_AddUninitialized((uint8_t*)(apAccumA + (uint64_t)0x10), ((uint8_t*)l18), t0, 8);
    if ((addUninitialized != 0xffffffffu)) {
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)apAccumA) + ((uint64_t)addUninitialized * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)apAccumA) + ((uint64_t)addUninitialized * (uint64_t)8))) = apNode;
            if ((apNode != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)apNode + 0x8));
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}

// @f4 0x1428140a0  bsshader/ShadowSceneNode.cpp:2061
struct QueuedObject
{
    void* object;
    float priority;
};

// qsort comparison of the queued objects of ShadowSceneNode::UpdateQueuedObjectLightingStart: highest value first.
int CompareLightLum(const void* left, const void* right)
{
    float leftPriority = static_cast<const QueuedObject*>(left)->priority;
    float fp2 = static_cast<const QueuedObject*>(right)->priority;
    if (leftPriority > fp2)
        return -1;
    return fp2 > leftPriority;
}

// @f4 0x142814180  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ShadowSceneNode_lambda_59a0ba7f_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ShadowSceneNode_lambda_59a0ba7f_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ShadowSceneNode_lambda_59a0ba7f_operator_call

// @f4 0x142814210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShadowSceneNode_lambda_79393ea8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ShadowSceneNode_lambda_79393ea8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ShadowSceneNode_lambda_79393ea8_operator_call

// @f4 0x142814230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShadowSceneNode_lambda_79393ea8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ShadowSceneNode_lambda_79393ea8_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_ShadowSceneNode_lambda_79393ea8_helper_func_cdecl

// @f4 0x142814260  bscore/BSTArray.inl:629
// An object counted by reference (the count at +8).
struct CountedObject
{
	void* vtable;
	volatile long m_uiRefCount;
};

// A counting pointer to it: taking the pointer adds a reference.
struct CountedPointer
{
	CountedObject* object;

	CountedPointer(CountedObject* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement(&object->m_uiRefCount);
	}
};

// A BSTArray of counting pointers.
struct CountedPointerArray
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10

	uint32_t BSTArray_Add_BSDeferredDecal(CountedObject* a_object);
};

// Appends a counting pointer to the object: one slot is added at the end, then the pointer is built in it. Returns
// the slot's index, or 0xFFFFFFFF when the array could not grow.
uint32_t CountedPointerArray::BSTArray_Add_BSDeferredDecal(CountedObject* a_object)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	uint32_t iindex = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer));
	if (iindex != 0xFFFFFFFF)
		new (static_cast<CountedPointer*>(allocator.data) + iindex) CountedPointer(a_object);
	return iindex;
}

// @f4 0x1428142d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add_BSLight {
struct BSLight {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(BSLight* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
    }
    BSLight* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add_BSLight(RefArray* array, BSLight* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add_BSLight

// @f4 0x142814340  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSPortalSharedNode {
struct BSPortalSharedNode {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(BSPortalSharedNode* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
    }
    BSPortalSharedNode* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSPortalSharedNode(RefArray* array, BSPortalSharedNode* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSPortalSharedNode

// @f4 0x142814520  bsshader/ShadowSceneNode.cpp:2240
void BSLight_AddFadeNodeLocked(void*, void*);
uint8_t BSDynamicObjectQueryManager_QEnabled();
uint8_t BSDynamicObjectQueryManager_QActive();
void BSDynamicObjectQueryManager_AddFadeNodeToLight(void*, void*);

void AddFadeNodeHelper_1(void* apLight, void* apFadeNode)
{
    if (BSDynamicObjectQueryManager_QEnabled() != 0) {
        if (BSDynamicObjectQueryManager_QActive() != 0) {
            BSDynamicObjectQueryManager_AddFadeNodeToLight(apLight, apFadeNode);
            return;
        }
    }
    BSLight_AddFadeNodeLocked(apLight, apFadeNode);
}

// @f4 0x142814570  bsshader/ShadowSceneNode.cpp:2227
namespace ns_AddFadeNodeHelper_0 {
extern "C" bool BSDynamicObjectQueryManager_QEnabled();
extern "C" bool BSDynamicObjectQueryManager_QActive();
extern "C" void BSDynamicObjectQueryManager_AddFadeNodeToLight(void* first, void* second);
extern "C" void BSLight_AddFadeNode(void* first, void* second);

// Resolves a combined check: only when both gates pass is the accept path taken.
// src: reasoned name from the call graph in the executable
void PassesCombinedCheck(void* apLight, void* apFadeNode) {
    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive()) {
        BSDynamicObjectQueryManager_AddFadeNodeToLight(apLight, apFadeNode);
        return;
    }
    BSLight_AddFadeNode(apLight, apFadeNode);
}
}   // namespace ns_AddFadeNodeHelper_0

// @f4 0x142814b20  bscore/bstarrayalg.h:197
namespace ns_Find_BSLight_ArrayEqualFunctor {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSLight*, BSLight*>: tells whether two items are the same.
struct BSLightEqualFunctor {
    bool operator()(const BSLight* a, const BSLight* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSLightPtrArray& arArray, BSLight*& arValue, uint32_t aiStartIndex, BSLightEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSLight**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSLight_ArrayEqualFunctor

// @f4 0x142814b70  bscore/bstarrayalg.h:220
namespace ns_Find_BSLight_BSTArrayHeapAllocator_BSLight {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSLightPtrArray& arArray, BSLight*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSLight**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSLight_BSTArrayHeapAllocator_BSLight

// @f4 0x142814bc0  bscore/bstarrayalg.h:197
namespace ns_Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom(void* const& item, uint32_t startIndex,
    const ArrayEqualFunctor<BSMultiBoundNode*,NiPointer<BSMultiBoundRoom> >& arFunctor) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom(void* const& arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSMultiBoundNode*,NiPointer<BSMultiBoundRoom> >& arFunctor) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom

// @f4 0x142814c10  bscore/bstarrayalg.h:220
namespace ns_Find_BSMultiBoundNode_BSTArrayHeapAllocator_NiPointer_BSMultiBoundRoom {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSMultiBoundNode_BSTArrayHeapAllocator_NiPointer_BSMultiBoundRoom(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMultiBoundNode_BSTArrayHeapAllocator_NiPointer_BSMultiBoundRoom

// @f4 0x142814c60  bscore/bstarrayalg.h:197
namespace ns_Find_BSPortal {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSPortal*, BSPortal*>: tells whether two items are the same.
struct BSPortalEqualFunctor {
    bool operator()(const BSPortal* a, const BSPortal* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSPortalPtrArray& arArray, BSPortal*& arValue, uint32_t aiStartIndex, BSPortalEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSPortal**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPortal

// @f4 0x142814cb0  bscore/bstarrayalg.h:220
namespace ns_Find_BSPortal_BSTArrayHeapAllocator_BSPortal {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSPortalPtrArray& arArray, BSPortal*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSPortal**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPortal_BSTArrayHeapAllocator_BSPortal

// @f4 0x142814d00  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_NiPointer_BSDeferredDecal_BSDFDecal_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start,
    const ArrayEqualFunctor<NiPointer<BSDeferredDecal::BSDFDecal>,BSDeferredDecal::BSDFDecal*>& arFunctor)
{
    int result = -1;
    uint32_t isize = arr->count;
    for (uint32_t i = start; i < isize && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}

// @f4 0x142814d50  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_BSDeferredDecal_BSDFDecal_BSTArray {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_NiPointer_BSDeferredDecal_BSDFDecal_BSTArray(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSDeferredDecal_BSDFDecal_BSTArray

// @f4 0x142814da0  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_BSLight {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BSLight(void* const& item, uint32_t startIndex, const ArrayEqualFunctor<NiPointer<BSLight>,NiPointer<BSLight> >& arFunctor) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_BSLight(void* const& arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<NiPointer<BSLight>,NiPointer<BSLight> >& arFunctor) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSLight

// @f4 0x142814df0  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_BSLight_BSTArrayHeapAllocator_NiPointer_BSLight {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_NiPointer_BSLight_BSTArrayHeapAllocator_NiPointer_BSLight(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSLight_BSTArrayHeapAllocator_NiPointer_BSLight

// @f4 0x142814e40  bscore/bstarrayalg.h:197
namespace ns_Find_BSPortalSharedNode {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BSPortalSharedNode(void* const& item, uint32_t startIndex,
    const ArrayEqualFunctor<NiPointer<NiAVObject>,BSPortalSharedNode*>& arFunctor) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_BSPortalSharedNode(void* const& arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<NiPointer<NiAVObject>,BSPortalSharedNode*>& arFunctor) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPortalSharedNode

// @f4 0x142814e90  bscore/bstarrayalg.h:215
namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode(void* const& arValue, uint32_t aiStartIndex) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode

// @f4 0x142815f20  bsshader/ShadowSceneNode.cpp:2364
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_1 {

// One step of the fade list: the light to process, followed by the engine's
// bookkeeping dword pair. Entries are walked in 16-byte steps and the walk
// stops at the first entry whose light is null.
struct LightListEntry
{
    BSLight* pLight;
    uint64_t unk08;
};

// The fading owner. flags at 0x108, spin lock at 0x140.
struct BSFadeNode
{
    uint8_t pad000[0x108];
    uint64_t m_uFlags;
    uint8_t pad110[0x30];
    BSSpinLock lock;
};

void BSShaderPropertyLightData_FenceAllLights(BSSpinLock* lock);
void BSShaderPropertyLightData_RemoveFencedLights(BSSpinLock* lock, BSFadeNode* owner);
bool BSDynamicObjectQueryManager_QEnabled();
bool BSDynamicObjectQueryManager_QActive();
void BSDynamicObjectQueryManager_AddFadeNodeToLight(BSLight* light, BSFadeNode* owner);
void BSDynamicObjectQueryManager_RemoveFencedLights(BSFadeNode* owner);
// BSLight_AddFadeNodeLocked = BSLight::AddFadeNodeLocked
void BSLight_AddFadeNodeLocked(BSLight* light, BSFadeNode* owner);

bool ShadowSceneNode_UpdateQueuedObjectLightingListT_1(BSFadeNode* apFadeNode, LightListEntry* apLightList)
{
    BSShaderPropertyLightData_FenceAllLights(&apFadeNode->lock);

    LightListEntry* entry = apLightList;
    BSLight* pscenelight = entry->pLight;
    while (pscenelight)
    {
        if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
            BSDynamicObjectQueryManager_AddFadeNodeToLight(pscenelight, apFadeNode);
        else
            BSLight_AddFadeNodeLocked(pscenelight, apFadeNode);

        ++entry;
        pscenelight = entry->pLight;
    }

    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
        BSDynamicObjectQueryManager_RemoveFencedLights(apFadeNode);
    else
        BSShaderPropertyLightData_RemoveFencedLights(&apFadeNode->lock, apFadeNode);

    apFadeNode->m_uFlags |= 0x40000000;
    return true;
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_1

// @f4 0x142815fe0  bsshader/ShadowSceneNode.cpp:2364
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_0 {

// One step of the fade list: the light to process, followed by the engine's
// bookkeeping dword pair. Entries are walked in 16-byte steps and the walk
// stops at the first entry whose light is null.
struct LightListEntry
{
    BSLight* pLight;
    uint64_t unk08;
};

// The fading owner. flags at 0x108, spin lock at 0x140.
struct BSFadeNode
{
    uint8_t pad000[0x108];
    uint64_t m_uFlags;
    uint8_t pad110[0x30];
    BSSpinLock lock;
};

void BSShaderPropertyLightData_FenceAllLights(BSSpinLock* lock);
void BSShaderPropertyLightData_RemoveFencedLights(BSSpinLock* lock, BSFadeNode* owner);
bool BSDynamicObjectQueryManager_QEnabled();
bool BSDynamicObjectQueryManager_QActive();
void BSDynamicObjectQueryManager_AddFadeNodeToLight(BSLight* light, BSFadeNode* owner);
void BSDynamicObjectQueryManager_RemoveFencedLights(BSFadeNode* owner);
// BSLight_AddFadeNode = BSLight::AddFadeNodeLocked
void BSLight_AddFadeNode(BSLight* light, BSFadeNode* owner);

bool ShadowSceneNode_UpdateQueuedObjectLightingListT_0(BSFadeNode* apFadeNode, LightListEntry* apLightList)
{
    BSShaderPropertyLightData_FenceAllLights(&apFadeNode->lock);

    LightListEntry* entry = apLightList;
    BSLight* pscenelight = entry->pLight;
    while (pscenelight)
    {
        if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
            BSDynamicObjectQueryManager_AddFadeNodeToLight(pscenelight, apFadeNode);
        else
            BSLight_AddFadeNode(pscenelight, apFadeNode);

        ++entry;
        pscenelight = entry->pLight;
    }

    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
        BSDynamicObjectQueryManager_RemoveFencedLights(apFadeNode);
    else
        BSShaderPropertyLightData_RemoveFencedLights(&apFadeNode->lock, apFadeNode);

    apFadeNode->m_uFlags |= 0x40000000;
    return true;
}

}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_0

// @f4 0x142816830  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSMultiBoundRoom_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct BSScrapArray_BSMultiBoundRoom_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    Member member;

    BSScrapArray_BSMultiBoundRoom_ptr* BSScrapArray_BSMultiBoundRoom_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
BSScrapArray_BSMultiBoundRoom_ptr* BSScrapArray_BSMultiBoundRoom_ptr::BSScrapArray_BSMultiBoundRoom_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_BSMultiBoundRoom_ctor

// @f4 0x142816860  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSPortal_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct BSScrapArray_BSPortal_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    Member member;

    BSScrapArray_BSPortal_ptr* BSScrapArray_BSPortal_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
BSScrapArray_BSPortal_ptr* BSScrapArray_BSPortal_ptr::BSScrapArray_BSPortal_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_BSPortal_ctor

// @f4 0x142816890  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct BSTArray_BSMultiBoundRoom_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    Member member;

    BSTArray_BSMultiBoundRoom_ptr_BSScrapArrayAllocator* BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
BSTArray_BSMultiBoundRoom_ptr_BSScrapArrayAllocator* BSTArray_BSMultiBoundRoom_ptr_BSScrapArrayAllocator::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor

// @f4 0x1428168c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct BSTArray_BSPortal_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    Member member;

    BSTArray_BSPortal_ptr_BSScrapArrayAllocator* BSTArray_BSPortal_BSScrapArrayAllocator_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
BSTArray_BSPortal_ptr_BSScrapArrayAllocator* BSTArray_BSPortal_ptr_BSScrapArrayAllocator::BSTArray_BSPortal_BSScrapArrayAllocator_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_ctor

// @f4 0x1428168f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_ctor {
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
RecordArray* BSTArray_BSShadowLight_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_ctor

// @f4 0x142816910  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142816930  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_uint

// @f4 0x142816990  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_ShadowSceneNode: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_ShadowSceneNode(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142816a30
namespace ns_BSScrapArray_BSMultiBoundRoom_dtor {
struct BSScrapArray_BSMultiBoundRoom_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSMultiBoundRoom_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSMultiBoundRoom_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSMultiBoundRoom_ptr::BSScrapArray_BSMultiBoundRoom_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSMultiBoundRoom_dtor

// @f4 0x142816a60
namespace ns_BSScrapArray_BSPortal_dtor {
struct BSScrapArray_BSPortal_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPortal_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSPortal_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSPortal_ptr::BSScrapArray_BSPortal_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPortal_dtor

// @f4 0x142816a90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor {
struct BSTArray_BSMultiBoundRoom_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSMultiBoundRoom_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSMultiBoundRoom_ptr_BSScrapArrayAllocator::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor

// @f4 0x142816ac0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_dtor {
struct BSTArray_BSPortal_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPortal_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSPortal_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSPortal_ptr_BSScrapArrayAllocator::BSTArray_BSPortal_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_dtor

// @f4 0x142816af0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_dtor {
struct BSShadowLight;  // BSShadowLight
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSShadowLight*, BSTArrayHeapAllocator>
struct BSShadowLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSShadowLight_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSShadowLightPtrArray::BSTArray_BSShadowLight_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_dtor

// @f4 0x142816b30  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of counted pointers.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_dtor();
};

// Destructor: releases every element and frees the storage.
void Array::BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_dtor()
{
    if (data)
    {
        NiRefObject** element = static_cast<NiRefObject**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
            NiRefObject* object = *element;
            if (object)
            {
                long count = _InterlockedDecrement(&object->refCount);
                if (count == 0)
                {
                    object->DeleteThis();
                }
            }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_dtor

// @f4 0x142816ba0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor {
struct NiPointer_BSLight { RefBase* m_pObject; };

struct BSTArray_NiPointer_BSLight {
    NiPointer_BSLight* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_BSLight::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor() {
    NiPointer_BSLight* p = pBuffer;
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
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor

// @f4 0x142816c70  bsshader/BSLight.h:205
namespace ns_BSLight_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSLight_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_BSLight_operator_new

// @f4 0x142816cc0  bsshader/BSShadowDirectionalLight.h:32
namespace ns_BSShadowDirectionalLight_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSShadowDirectionalLight_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_BSShadowDirectionalLight_operator_new

// @f4 0x142816d10  bsshader/ShadowSceneNode.h:83
namespace ns_BSDeferredDecal_BSDFDecal_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSDeferredDecal_BSDFDecal_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_operator_delete

// @f4 0x142816d60  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSMultiBoundRoom_operator_assign_ShadowSceneNode(OwnedRef** destination, OwnedRef* const* arPtr) {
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

// @f4 0x142816f60
namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_scalar_deleting_dtor {
struct NiPointer_BSDeferredDecal_BSDFDecal { layout::BSDeferredDecal_BSDFDecal* m_pObject; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSDeferredDecal_BSDFDecal_scalar_deleting_dtor(NiPointer_BSDeferredDecal_BSDFDecal* self, uint32_t flags) {
    layout::BSDeferredDecal_BSDFDecal* ref = self->m_pObject;
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_scalar_deleting_dtor

// @f4 0x142816fd0
namespace ns_NiPointer_BSLight_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSLight_scalar_deleting_dtor(layout::NiPointer_BSLight* self, uint32_t flags) {
    BSLight* ref = self->m_pObject;
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_NiPointer_BSLight_scalar_deleting_dtor

// @f4 0x142817040
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSDeferredDecal_BSDFDecal_dtor(void*, int);

void* BSDeferredDecal_BSDFDecal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDeferredDecal_BSDFDecal_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x1428170a0
namespace ns_ShadowSceneNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void ShadowSceneNode_dtor(void*, int);

void* ShadowSceneNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ShadowSceneNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_ShadowSceneNode_scalar_deleting_dtor

// @f4 0x142817100  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Add {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSLight* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSLightPtrArray::Add(BSLight* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSLight*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSLight**>(data)[iindex]) BSLight*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Add

// @f4 0x142817160  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A scrap array of pointer-sized items.
struct ScrapPointerArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode(void* const& a_item);
};

// Appends a copy of a_item and returns its index (the array grows through the scrap allocator's functor).
uint32_t ScrapPointerArray::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode(void* const& amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t iindex = base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
    new (&static_cast<void**>(data)[iindex]) void*(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode

// @f4 0x1428171c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode_2 {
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
uint32_t BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode_2(ScrapPointerArray* array, void* const& aValue)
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
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode_2

// @f4 0x142817220  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSPortal_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSPortal_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[iindex]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Add

// @f4 0x142817280  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add {


// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct BSLightNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSLight>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSLightNiPtrArray::Add(const NiPointer<BSLight>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSLight>));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSLight>*>(data)[iindex]) NiPointer<BSLight>(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add

// @f4 0x1428172f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_AddUninitialized {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSLightPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSLight*));
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142817330  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_AddUninitialized {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiBoundNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMultiBoundNode*));
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142817370  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_AddUninitialized {
struct BSMultiBoundRoom;  // BSMultiBoundRoom
class ScrapHeap;

// BSTArray<BSMultiBoundRoom*, BSScrapArrayAllocator>
struct BSMultiBoundRoomPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiBoundRoomPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMultiBoundRoom*));
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1428173b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_AddUninitialized {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPortalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPortal*));
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1428173f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiPointer_BSDeferredDecal_BSDFDecal {
struct NiPointerBSDeferredDecal_BSDFDecal;  // NiPointer<BSDeferredDecal::BSDFDecal>

// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>
struct NiPointerBSDeferredDecal_BSDFDecalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSDeferredDecal_BSDFDecalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSDeferredDecal::BSDFDecal>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiPointer_BSDeferredDecal_BSDFDecal

// @f4 0x142817430  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSLight;  // NiPointer<BSLight>

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLightArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLight>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142817470  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Clear {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMultiBoundNodePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Clear

// @f4 0x1428174a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Clear

// @f4 0x1428174d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPortal_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPortal_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_Clear

// @f4 0x142817500  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Clear {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPortalPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Clear

// @f4 0x142817530  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_Clear {
struct BSShadowLight;  // BSShadowLight

// BSTArray<BSShadowLight*, BSTArrayHeapAllocator>
struct BSShadowLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSShadowLightPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_Clear

// @f4 0x142817560  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear {
struct NiPointer_BSDeferredDecal_BSDFDecal {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_BSDeferredDecal_BSDFDecal {
    NiPointer_BSDeferredDecal_BSDFDecal* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_BSDeferredDecal_BSDFDecal::BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    NiPointer_BSDeferredDecal_BSDFDecal* p = pBuffer;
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
}   // namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear

// @f4 0x1428175e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear {
struct NiPointer_BSLight {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_BSLight {
    NiPointer_BSLight* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_BSLight::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    NiPointer_BSLight* p = pBuffer;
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
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear

// @f4 0x1428176c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSDeferredDecal {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_BSDeferredDecal(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSDeferredDecal

// @f4 0x142817710  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_DestructItems

// @f4 0x142817800  bsshader/ShadowSceneNode.h:143
namespace ns_ShadowSceneNode_GetRTTI {
extern const NiRTTI ShadowSceneNode_ms_RTTI;

class ShadowSceneNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ShadowSceneNode::GetRTTI() const
{
    return &ShadowSceneNode_ms_RTTI;
}
}   // namespace ns_ShadowSceneNode_GetRTTI

// @f4 0x142817810  gamebryo/corelibs/nimain/NiDirectionalLight.inl:18
namespace ns_NiDirectionalLight_GetWorldDirection {
    struct NiDirectionalLight { char m_pad[1];
    NiDirectionalLight* GetWorldDirection();
};
NiDirectionalLight* NiDirectionalLight::GetWorldDirection() { return (NiDirectionalLight*)(this + 0x170); }
}   // namespace ns_NiDirectionalLight_GetWorldDirection

// @f4 0x142817820  gamebryo/corelibs/nimain/NiPointLight.inl:49
namespace ns_NiPointLight_GetWorldLocation {
    struct NiPointLight { char m_pad[1];
    NiPointLight* GetWorldLocation();
};
NiPointLight* NiPointLight::GetWorldLocation() { return (NiPointLight*)(this + 0xa0); }
}   // namespace ns_NiPointLight_GetWorldLocation

// @f4 0x142817830  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve

// @f4 0x142817880  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode {
class NiRTTI;
class NiCullingProcess {
public:
    virtual void* Get();  // slot 0
public:
    bool IsExactKindOf(const NiRTTI* expected);
};

// True when slot 0 returns the given pointer.
bool NiCullingProcess::IsExactKindOf(const NiRTTI* pkRTTI)
{
    return Get() == pkRTTI;
}
}   // namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode

// @f4 0x1428178a0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode_2 {
class NiRTTI;
class NiCullingProcess {
public:
    virtual void* Get();  // slot 0
};

// True when the other object exists and slot 0 returns this one.
bool NiCullingProcess_IsExactKindOf_ShadowSceneNode_2(void* pkRTTI, NiCullingProcess* pkObject)
{
    if (!pkObject) {
        return false;
    }
    return pkObject->Get() == pkRTTI;
}
}   // namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode_2

// @f4 0x1428178d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_MoveItems {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSMultiBoundNodePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSMultiBoundNode*));
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x142817900  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}

// @f4 0x142817930  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_MoveItems {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPortalPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSPortal*));
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_MoveItems

// @f4 0x142817960  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSDeferredDecal {
struct NiPointerBSDeferredDecal_BSDFDecal;  // NiPointer<BSDeferredDecal::BSDFDecal>

// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>
struct NiPointerBSDeferredDecal_BSDFDecalArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSDeferredDecal_BSDFDecalArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSDeferredDecal::BSDFDecal>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSDeferredDecal

// @f4 0x142817990  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSLight;  // NiPointer<BSLight>

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLightArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSLight>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_MoveItems

// @f4 0x142817b30  bscore/BSTArray.inl:1040
void BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x142817b90  bscore/BSTArray.inl:1040
void BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}

// @f4 0x142817c00  bscore/BSTArray.inl:1040
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* data;             // +0x00
    uint32_t unk08;         // Q4 debt
    uint32_t unk0c;         // Q4 debt
    BSTArrayBase f10;       // +0x10 (size at +0x10)

    void BSTArray_BSPortal_BSTArrayHeapAllocator_Remove(uint32_t p2, uint32_t p3);
};

void Cls::BSTArray_BSPortal_BSTArrayHeapAllocator_Remove(uint32_t self, uint32_t aiIndex)
{
    if (aiIndex == f10.size) {
        if (data != 0) {
            f10.size = 0;
        }
    } else {
        f10.MoveItems(data, self, self + aiIndex, f10.size - self - aiIndex, 8);
        f10.size -= aiIndex;
    }
}

// @f4 0x142817c60  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSDeferredDecal {
extern "C" long _InterlockedDecrement(long volatile* value);


class BSDeferredDecal {
public:
    class BSDFDecal : public NiRefObject {};
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x142817c60
void BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BSDeferredDecal::BSDFDecal> Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BSDeferredDecal

// @f4 0x142817d40  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove {



// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x142817d40
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLightArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<BSLight>* items = (NiPointer<BSLight>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLight>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLight>* items = (NiPointer<BSLight>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<BSLight>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<BSLight>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove

// @f4 0x142817e20  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveAt {
// A reference-counted light pointer: the element of the light array.
struct LightPtr {
    void* m_pObject;
};

// A light array: its heap block, then the element count at offset 0x10.
struct BSTArray_NiPointer_BSLight {
    LightPtr* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0C;
    uint32_t iSize;
};

// A position in the array.
struct BSTArrayIterator_NiPointer_BSLight {
    const LightPtr* pCurrent;
};

// An element index, narrowed to 32 bits where it is used.
struct ArrayIndex {
    __int64 value;

    operator unsigned int() const { return (unsigned int)value; }
};

void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove(BSTArray_NiPointer_BSLight* array, unsigned int index, unsigned int count);

// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the given position and writes the position of its successor to the result,
// or null when the array became empty, and returns that result.
BSTArrayIterator_NiPointer_BSLight* BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveAt(BSTArray_NiPointer_BSLight* array, BSTArrayIterator_NiPointer_BSLight* result, const BSTArrayIterator_NiPointer_BSLight* aWhere)
{
    ArrayIndex index = { aWhere->pCurrent - array->pBuffer };
    BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove(array, index, 1u);
    if (array->iSize == 0) {
        result->pCurrent = nullptr;
    } else {
        result->pCurrent = array->pBuffer + index;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveAt

// @f4 0x142817e90  bscore/BSTArray.inl:1121
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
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

struct BSTArrayIterator_NiPointer_BSLight {
    BSTArrayIterator_NiPointer_BSLight(SmartPtr* p) : pCurrent(p) {}
    BSTArrayIterator_NiPointer_BSLight(const BSTArrayIterator_NiPointer_BSLight& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_NiPointer_BSLight() {}

    SmartPtr* pCurrent;
};

struct SmartPtrArray {
    BSTArrayIterator_NiPointer_BSLight BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_NiPointer_BSLight pos);

    uint32_t IndexOf(BSTArrayIterator_NiPointer_BSLight it) { return (uint32_t)(it.pCurrent - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayIterator_NiPointer_BSLight SmartPtrArray::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_NiPointer_BSLight aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return BSTArrayIterator_NiPointer_BSLight(0);
    }
    return BSTArrayIterator_NiPointer_BSLight(Data() + index);
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x142817f50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint {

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

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t iitemsToMove = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - iitemsToMove, iitemsToMove, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x142818210  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSShadowLight_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_SetSize

// @f4 0x142b4b550  bsshader/ShadowSceneNode.cpp:88
namespace ns_init_ShadowSceneNode_HEMISPHERE_FOV_RAD {
extern float DEG_TO_RAD_ShadowSceneNode;
extern float ShadowSceneNode_HEMISPHERE_FOV_RAD;

void init_ShadowSceneNode_HEMISPHERE_FOV_RAD()
{
	ShadowSceneNode_HEMISPHERE_FOV_RAD = 180.0f * DEG_TO_RAD_ShadowSceneNode;
}
}   // namespace ns_init_ShadowSceneNode_HEMISPHERE_FOV_RAD

// @f4 0x142b4b570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode();

void init_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode

// @f4 0x142b4b580  bsshader/ShadowSceneNode.cpp:89
namespace ns_init_ShadowSceneNode_OMNI_FOV_RAD {
extern float DEG_TO_RAD_ShadowSceneNode;
extern float ShadowSceneNode_OMNI_FOV_RAD;

void init_ShadowSceneNode_OMNI_FOV_RAD()
{
	ShadowSceneNode_OMNI_FOV_RAD = 360.0f * DEG_TO_RAD_ShadowSceneNode;
}
}   // namespace ns_init_ShadowSceneNode_OMNI_FOV_RAD

// @f4 0x142b4b5a0  bsshader/ShadowSceneNode.cpp:80
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration ShadowSceneNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the ShadowSceneNode type by name.  src: STRING "ShadowSceneNode"
void init_ShadowSceneNode_ms_RTTI()
{
    NiRTTI_ctor(&ShadowSceneNode_ms_RTTI, "ShadowSceneNode", &NiNode_ms_RTTI);
}

// @f4 0x142b4b620  bsshader/ShadowSceneNode.cpp:2924
namespace ns_init_kTempFrustum {
struct GlobalObject;
extern GlobalObject kTempFrustum;
void BSCompoundFrustum_ctor(GlobalObject* object);
void atexit_kTempFrustum();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_kTempFrustum()
{
    BSCompoundFrustum_ctor(&kTempFrustum);
    return atexit_atonexit(atexit_kTempFrustum);
}
}   // namespace ns_init_kTempFrustum

// @f4 0x142c08fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode

// @f4 0x142c08ff0
namespace ns_atexit_kTempFrustum {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kTempFrustum;
void BSCompoundFrustum_dtor(void *object);

void atexit_kTempFrustum() { BSCompoundFrustum_dtor(&kTempFrustum); }
}   // namespace ns_atexit_kTempFrustum
