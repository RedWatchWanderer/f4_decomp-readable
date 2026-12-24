// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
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

// @f4 0x14280f220
namespace ns_ShadowSceneNode_PreOnVisible {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Object
{
	char pad00[0x224];
	unsigned char u224;
};

extern unsigned char BSShaderManager_St_cSceneGraph;
extern unsigned __int64 BSShaderManager_spCamera;
void BSCullingProcess_ClearSharedMap(Arg1*);

void ShadowSceneNode_PreOnVisible(Object* apThis, Arg1* apArg1)
{
	BSCullingProcess_ClearSharedMap(apArg1);
	unsigned char v0 = apThis->u224;
	unsigned __int64 v1 = apArg1->u18;
	BSShaderManager_St_cSceneGraph = (unsigned char)v0;
	BSShaderManager_spCamera = v1;
}
}   // namespace ns_ShadowSceneNode_PreOnVisible

// @f4 0x14280f280
namespace ns_ShadowSceneNode_AddLight_bool {
// src: PC_PDB_2019 0x14280f280 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

class BSLensFlareRenderData;
class NiAVObject;
class NiLight;
class NiTexture;

// src: PDB 1.10.155 (16 bytes, aligned to 16 as the PDB's layouts show: the creation parameters' rotation sits at
// 0x80 and the structure is 0xB0 long; its union is not used here)
class __declspec(align(16)) NiPoint4
{
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (member: three rows)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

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

// @f4 0x14280f890
namespace ns_ShadowSceneNode_AddLight_BSLight {
class BSLight {
public:
    uint64_t unk00;
    volatile long refCount;    // +0x08
    uint8_t unk0c[0x138 - 0x0c];
    uint64_t stamp;            // +0x138
};

struct Item {
    explicit Item(BSLight* a_object) : object(a_object)
    {
        if (a_object) {
            _InterlockedIncrement(&a_object->refCount);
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
    ItemArray items;     // +0x1a0
    uint8_t unk1b8[0x18];
    BSSpinLock lock;               // +0x1d0
    uint8_t unk1d8[0x238 - 0x1d8];
    uint64_t stamp;                // +0x238
};

// src: PC_PDB_2019 0x14280f890
// Adds a reference to the light to the list (under the lock) and stamps the light with the node's stamp.
void ShadowSceneNode::AddLight(BSLight* apLight)
{
    lock.Lock();
    items.Push(apLight);
    apLight->stamp = stamp;
    lock.Unlock();
}
}   // namespace ns_ShadowSceneNode_AddLight_BSLight

// @f4 0x14280fa80
namespace ns_ShadowSceneNode_AddDecal {
namespace BSDeferredDecal {

class BSDFDecal {
public:
    uint64_t unk00;
    long refCount;
};

} // namespace BSDeferredDecal

struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ShadowSceneNode {
    void AddDecal(BSDeferredDecal::BSDFDecal* item); // src: PC_PDB_2019 0x14280fa80
    uint8_t unk00[0x1d8];
    Array array;
    long lockFlag;
};

void ShadowSceneNode::AddDecal(BSDeferredDecal::BSDFDecal* item)
{
    if (item == 0)
        return;

    long* lock = &this->lockFlag;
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

    Array& array = this->array;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array.allocator);
    uint32_t index = array.base.AddUninitialized(functor, array.allocator.capacity, 8);

    if (index != 0xFFFFFFFF) {
        BSDeferredDecal::BSDFDecal** slot = reinterpret_cast<BSDeferredDecal::BSDFDecal**>(array.allocator.data) + index;
        if (slot != 0) {
            *slot = item;
            _InterlockedIncrement(&item->refCount);
        }
    }

    if (lock != 0) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_ShadowSceneNode_AddDecal

// @f4 0x14280fb60
namespace ns_ShadowSceneNode_RemoveDecal {
extern void (*imp_Sleep)(unsigned long);

struct Decal
{
    void* unk00;
};

struct SpinLock
{
    uint32_t owningThread;
};

struct DecalArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct SceneNode
{
    uint8_t unk00[0x1d8];
    DecalArray decals;
    SpinLock decalListLock;
};

void BSTArray_Remove_BSDeferredDecal(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count);

static inline uint32_t Find(const DecalArray* decals, Decal* decal)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = decals->size;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (((Decal**)decals->data)[index] == decal)
            found = index;
    }
    return found;
}

// src: PC_PDB_2019 0x14280fb60
void ShadowSceneNode_RemoveDecal(SceneNode* node, Decal* decal)
{
    SpinLock* lock = &node->decalListLock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0)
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

    DecalArray* array = &node->decals;
    uint32_t found = Find(array, decal);
    if (found < node->decals.size)
        BSTArray_Remove_BSDeferredDecal(array, found, 1);

    if (lock != 0)
    {
        _mm_mfence();
        _InterlockedExchange((long*)&lock->owningThread, 0);
    }
}
}   // namespace ns_ShadowSceneNode_RemoveDecal

// @f4 0x14280fc30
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
	void* pCamera;
	void* pExtra;
	unsigned int uiFlags;
	NiUpdateData() : fTime(0.0f), pCamera(0), pExtra(0), uiFlags(0) {}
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
	virtual void vf01();
	virtual const NiRTTI* GetRTTI() const;
	virtual void vf03();
	virtual NiNode* IsNode();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf0a();
	virtual void vf0b();
	virtual void vf0c();
	virtual void vf0d();
	virtual void vf0e();
	virtual void vf0f();
	virtual void vf10();
	virtual void vf11();
	virtual void vf12();
	virtual void vf13();
	virtual NiLight* IsLight();
	char pad[0x128 - 8];
	void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {public:
	NiAVObject** pChildData;
	unsigned short usCapacity;
	unsigned short usEndIndex;
};

class NiLight : public NiAVObject {public:
	char pad2[0x10];
	NiPoint3 kRadius;
};

class BSLight;

class ShadowSceneNode {public:
	BSLight* AddLight(NiLight* light, bool flag);
	unsigned int AddAllLightsFromNode_Recurse(NiNode* apNode, float afDefaultRadius);
};

// src: PC_PDB_2019 0x14280fc30
unsigned int ShadowSceneNode::AddAllLightsFromNode_Recurse(NiNode* apNode, float afDefaultRadius)
{
	unsigned int count = 0;
	float zero = 0.0f;
	for (unsigned int i = 0; i < apNode->usEndIndex; i++) {
		NiAVObject* child = apNode->pChildData[i];
		if (!child)
			continue;
		NiNode* node = child->IsNode();
		if (node) {
			count += AddAllLightsFromNode_Recurse(node, afDefaultRadius);
			continue;
		}
		NiLight* light = child->IsLight();
		if (!light)
			continue;
		AddLight(light, true);
		NiUpdateData updateData;
		light->Update(updateData);
		bool isKind = light->GetRTTI()->IsKindOf(&NiPointLight_ms_RTTI);
		NiLight* pointLight = isKind ? light : 0;
		if (pointLight) {
			pointLight->kRadius = NiPoint3(afDefaultRadius, 0.0f, 0.0f);
		}
		count++;
	}
	return count;
}
}   // namespace ns_ShadowSceneNode_AddAllLightsFromNode_Recurse

// @f4 0x14280fd90
namespace ns_ShadowSceneNode_RemoveLight_NiLight {
struct Item
{
    char pad00[0xb8];
    void* key;
};

struct ItemArray
{
    Item** data;
    uint64_t capacity;
    uint32_t size;
    uint32_t pad;

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

struct Owner
{
    char pad00[0x158];
    ItemArray a;      // 0x158
    ItemArray b;      // 0x170
    ItemArray c;      // 0x188
    char pad1a0[0x318 - 0x1a0];
    uint8_t enabled;            // 0x318

    void ShadowSceneNode_RemoveLight_NiLight(void* key);
};

void ShadowSceneNode_RemoveLight_NiPointer(Owner* self, Item** it, void* key);

struct Remove
{
    Owner* self;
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
inline int ForEach(ItemArray& arr, F& visitor)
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

void Owner::ShadowSceneNode_RemoveLight_NiLight(void* key)
{
    if (!key || !enabled)
        return;
    Remove visitor = { this, key };
    if (ForEach(a, visitor) == 1 && ForEach(b, visitor) == 1)
        ForEach(c, visitor);
}
}   // namespace ns_ShadowSceneNode_RemoveLight_NiLight

// @f4 0x142810020
namespace ns_ShadowSceneNode_RemoveQueuedLight {
class NiAVObject;
class BSPortalGraph;

class BSLensFlareRenderData
{
public:
    void ClearTextures();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Pointer iterator over a BSTArray's items.
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayIterator& arIter) const { return pItem != arIter.pItem; }

    T* pItem;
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
    virtual void Unk01();
    virtual void Unk02();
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    NiPointer<NiAVObject> spLight;          // +0xb8
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    BSPortalGraph* pPortalGraph;            // +0x138
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint8_t unk170;
    bool bAmbientLight;                     // +0x171
    uint8_t unk172;
    uint8_t unk173;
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
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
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
    void* spFog;                                                             // +0x230
    BSPortalGraph* pBSPortalGraph;                                           // +0x238
    BSTArray<BSShadowLight*, BSTArrayHeapAllocator> lShadowLightAccum;       // +0x240
};

// src: PC_PDB_2019 0x142810020
void ShadowSceneNode::RemoveQueuedLight(const NiPointer<BSLight>& apSSLight)
{
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>* pLightList = &lLightList;

    if (apSSLight.m_pObject->GetIsShadowLight())
    {
        pLightList = &lShadowLightList;
        for (BSShadowLight*& pShadowLight : lShadowLightAccum)
        {
            if (pShadowLight == apSSLight.m_pObject)
                pShadowLight = nullptr;
        }
    }
    else if (apSSLight.m_pObject->bAmbientLight)
    {
        pLightList = &lAmbientLightList;
    }

    if (apSSLight.m_pObject->pPortalGraph == pBSPortalGraph && pBSPortalGraph)
        apSSLight.m_pObject->RemoveFromPortalGraph();

    uint32_t uiIndex = pLightList->GetIndex(apSSLight);
    if (uiIndex < pLightList->size)
    {
        pLightList->Remove(uiIndex, 1);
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

// @f4 0x142810180
namespace ns_ShadowSceneNode_RemoveLightsFromObject {
struct Object_142810180 {
    char pad00[8];
    uint32_t count;      // 08
    char pad0c[0x134];
    char list[8];        // 140
};
uint32_t BSShaderPropertyLightData_GetNumberofLights(void* list);
void BSShaderPropertyLightData_RemoveFromLights(void* list, Object_142810180* object);

// True when the object's count exceeds the list's (BSShaderPropertyLightData_GetNumberofLights); then updates the list (BSShaderPropertyLightData_RemoveFromLights).
bool ShadowSceneNode_RemoveLightsFromObject(void* self, Object_142810180* object)
{
    uint32_t count = object->count;
    bool more = true;
    if (count <= BSShaderPropertyLightData_GetNumberofLights(object->list)) {
        more = false;
    }
    BSShaderPropertyLightData_RemoveFromLights(object->list, object);
    return more;
}
}   // namespace ns_ShadowSceneNode_RemoveLightsFromObject

// @f4 0x1428103c0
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

// src: PC_PDB_2019 (BSLight)
class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (BSPortalGraph)
class BSPortalGraph
{
public:
    void ProcessQueuedRemovals() throw();
};

// src: PC_PDB_2019 (ShadowSceneNode: the lights queued for removal at 0x1b8 under the lock at 0x1d0, the portal graph at
// 0x238)
class ShadowSceneNode
{
public:
    void ProcessQueuedRemovals() throw();
    void RemoveQueuedLight(const NiPointer<BSLight>& arspLight) throw();

    char cData00[0x1b8];
    BSTArray<NiPointer<BSLight> > kLightQueueRemove;   // 0x1b8
    BSSpinLock kLightQueueRemoveLock;                  // 0x1d0
    char cData1d8[0x238 - 0x1d8];
    BSPortalGraph* pPortalGraph;                       // 0x238
};

// Removes the lights queued for removal, then lets the portal graph do the same.
// src: PC_PDB_2019 0x1428103c0
void ShadowSceneNode::ProcessQueuedRemovals()
{
    {
        BSAutoLock<BSSpinLock> kLock(kLightQueueRemoveLock);
        BSTArray<NiPointer<BSLight> >::iterator it = kLightQueueRemove.begin();
        BSTArray<NiPointer<BSLight> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<NiPointer<BSLight> >::iterator itEnd = kLightQueueRemove.end(); rit != itEnd; ++rit)
        {
            if ((*rit).m_pObject)
                RemoveQueuedLight(*rit);
        }
        kLightQueueRemove.Clear();
    }
    if (pPortalGraph)
        pPortalGraph->ProcessQueuedRemovals();
}
}   // namespace ns_ShadowSceneNode_ProcessQueuedRemovals

// @f4 0x1428104d0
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
struct SceneItem;
struct SceneItemMethods {
  void (*destruct)(SceneItem *);
  void (*deleteThis)(SceneItem *);
};
struct SceneItem {
  SceneItemMethods *methods;
  long refCount;
};
struct SceneItemPtr {
  SceneItem *object;
  void release() {
    SceneItem *p = object;
    if (p) {
      long remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        p->methods->deleteThis(p);
    }
  }
};
struct SceneItems {
  struct Iterator {
    SceneItemPtr *cursor;
    Iterator(SceneItemPtr *p) : cursor(p) {}
    SceneItemPtr &operator*() const { return *cursor; }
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
  SceneItemPtr *data() const {
    return static_cast<SceneItemPtr *>(allocator.data);
  }
  bool empty() const { return !storage.size; }
  void clearStorage() {
    SceneItemPtr *first = data();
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
struct RenderPass {
  char renderState[0x148];
  unsigned counts[3];
  SceneItems active[3];
  SceneItems added, removed;
  BSSpinLock lock;
  char viewState[0x4d];
  bool skipUpdate;
  char renderingFlags[0xf2];
  bool changed;
};
extern RenderPass *BSShaderManager_St[5];
extern unsigned BSDFTiledLighting_uiNumLights[], BSDFTiledLighting_uiBuffer;
extern void ShadowSceneNode_AddQueuedLight(RenderPass *, SceneItem *);
extern void ShadowSceneNode_RemoveQueuedLight(RenderPass *, SceneItemPtr &);
extern unsigned ShadowSceneNode_UpdateLightList(RenderPass *, SceneItems &, RenderView *);
void ShadowSceneNode_ProcessAllQueuedLights(RenderView *view) {
  BSDFTiledLighting_uiNumLights[BSDFTiledLighting_uiBuffer] = 0;
  for (unsigned n = 0; n < 5; ++n) {
    RenderPass *pass = BSShaderManager_St[n];
    if (!pass)
      continue;
    lockScene(pass->lock);
    {
      auto &&it = pass->added.begin();
      auto last = pass->added.end();
      for (; it != last; ++it) {
        SceneItemPtr &item = *it;
        if (item.object)
          ShadowSceneNode_AddQueuedLight(pass, item.object);
      }
    }
    {
      auto &&it = pass->removed.begin();
      auto last = pass->removed.end();
      for (; it != last; ++it) {
        SceneItemPtr &item = *it;
        if (item.object)
          ShadowSceneNode_RemoveQueuedLight(pass, item);
      }
    }
    pass->added.clearStorage();
    pass->removed.clearStorage();
    pass->changed = true;
    if (!pass->skipUpdate) {
      pass->counts[0] = ShadowSceneNode_UpdateLightList(pass, pass->active[0], view);
      pass->counts[1] = ShadowSceneNode_UpdateLightList(pass, pass->active[1], view);
      pass->counts[2] = ShadowSceneNode_UpdateLightList(pass, pass->active[2], view);
    }
    unlockScene(pass->lock);
  }
}
}   // namespace ns_ShadowSceneNode_ProcessAllQueuedLights

// @f4 0x142810740
namespace ns_ShadowSceneNode_RemoveAllLights {
class BSLight;

class BSShadowLight {
public:
    uint8_t prefix[0x1B0];
    uint32_t shadowAccumIndex;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return pointer; }

private:
    T* pointer;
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
    BSTArray<NiPointer<BSLight>> lights;
    BSTArray<NiPointer<BSLight>> shadowLights;
    BSTArray<NiPointer<BSLight>> ambientLights;
    uint8_t otherLightState[0xA0];
    BSTArray<BSShadowLight*> activeShadowLights;
};

// src: PC_PDB_2019 0x142810740
void ShadowSceneNode::RemoveAllLights()
{
    for (auto light = lights.begin(), end = lights.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    for (auto light = shadowLights.begin(), end = shadowLights.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    for (auto light = ambientLights.begin(), end = ambientLights.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    InvalidateShadowAccumFlags();
}

// src: PC_PDB_2019 0x142811ce0
inline void ShadowSceneNode::InvalidateShadowAccumFlags()
{
    for (auto light = activeShadowLights.begin(), end = activeShadowLights.end(); light != end; light++) {
        if (*light) {
            (*light)->shadowAccumIndex = 0xFF;
            *light = nullptr;
        }
    }
}
}   // namespace ns_ShadowSceneNode_RemoveAllLights

// @f4 0x142810c00
namespace ns_ShadowSceneNode_UpdateLightHavokCaster {
class BSCullingProcess;
class BSLight;
class BSPortalGraph;
class NiAVObject;
class ShadowSceneNode;
class BSLight {
public:
    void AddObject(NiAVObject *, BSCullingProcess *, bool);
    void RemoveAllObjects();
};
class BSPortalGraph {
public:
    NiAVObject * GetAlwaysRenderAt(unsigned int) const;
    unsigned int GetAlwaysRenderArrayCount() const;
};
class ShadowSceneNode {
public:
    void UpdateLightHavokCaster(BSLight * apSSLight);
};

inline uint8_t * acc_0x238_2(uint8_t *r) { return *(uint8_t * *)(r + 0x238); }

// src: PC_PDB_2019 0x142810c00
void ShadowSceneNode::UpdateLightHavokCaster(BSLight * apSSLight)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSSLight;
    int64_t *v1;
    uint8_t *v2;
    uint32_t v3;
    uint32_t v4;

    ((BSLight *)(a1))->RemoveAllObjects();
    v4 = 0;
    for (v3 = 0; v3 < *(uint16_t *)(self + 0x132); v3 = v3 + 1) {
        v1 = *(int64_t **)(*(int64_t *)(self + 0x128) + (uint64_t)v3 * 8);
        if (v1 != (int64_t *)0x0) {
            v2 = (uint8_t *)(*(uint64_t (**)(int64_t *))(*v1 + 0x20))(v1);
            if (v2 != (uint8_t *)0x0) {
                ((BSLight *)(a1))->AddObject((NiAVObject *)(v2), (BSCullingProcess *)((uint8_t *)0x0), false);
            }
        }
    }
    if (*(uint8_t **)(self + 0x238) != (uint8_t *)0x0) {
        v3 = ((BSPortalGraph *)(*(uint8_t **)(self + 0x238)))->GetAlwaysRenderArrayCount();
        if (v3 != 0) {
            do {
                v2 = ((uint8_t *)(((BSPortalGraph *)(*(uint8_t **)(self + 0x238)))->GetAlwaysRenderAt(v4)));
                if (v2 != (uint8_t *)0x0) {
                    ((BSLight *)(a1))->AddObject((NiAVObject *)(v2), (BSCullingProcess *)((uint8_t *)0x0), false);
                }
                v4 = v4 + 1;
                v3 = ((BSPortalGraph *)(acc_0x238_2((uint8_t *)(self))))->GetAlwaysRenderArrayCount();
            } while (v4 < v3);
        }
    }
    return;
}
}   // namespace ns_ShadowSceneNode_UpdateLightHavokCaster

// @f4 0x142810ce0
namespace ns_ShadowSceneNode_UpdateQueuedDynamicLight {
// Three single-precision components.  src: reasoned name
struct Float3 {
    Float3() {}
    Float3(float a, float b, float c) : x(a), y(b), z(c) {}
    Float3(const Float3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

// The effect settings source.  src: reasoned name
struct EffectSettings {
    char pad00[0xa0];
    Float3 lightDirection;   // +0xa0
    char padac[0x108 - 0xac];
    uint8_t shadowFlag;      // +0x108
};

// The effect instance updated from the settings.  src: reasoned name
struct EffectInstance {
    char pad00[0x18];
    uint32_t type;           // +0x18
    char pad1c[0x90 - 0x1c];
    Float3 lightDirection;   // +0x90
    char pad9c[0xb8 - 0x9c];
    EffectSettings* settings;  // +0xb8
    char padc0[0x170 - 0xc0];
    uint8_t enabled;         // +0x170
    uint8_t pad171;
    uint8_t castShadow;      // +0x172
};

extern "C" void BSLight_RemoveAllObjects(EffectInstance* self);
extern "C" void ShadowSceneNode_UpdateQueuedLight(void* owner, EffectInstance* self);

// Refreshes the effect's lighting from its settings.  src: reasoned name
void ShadowSceneNode_UpdateQueuedDynamicLight(void* owner, EffectInstance* self)
{
    if (!self->enabled)
        return;
    if (!self->castShadow)
        return;

    EffectSettings* settings = self->settings;
    if ((settings->shadowFlag & 1) != 0) {
        BSLight_RemoveAllObjects(self);
        return;
    }

    if (self->type == 0xff)
        return;

    self->lightDirection = Float3(settings->lightDirection);
    ShadowSceneNode_UpdateQueuedLight(owner, self);
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedDynamicLight

// @f4 0x142810d50
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingStart_NiAVObject {
class BSFadeNode;
class NiNode;
class NiSwitchNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
struct NiRTTI;
namespace BSStringPool { struct Entry; }
class BSFixedString { BSStringPool::Entry* entry; };
template <class T> class NiPointer { T* object; };
struct NiBound { NiPoint3 center; float radius; };
class NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};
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
    bool IsFadeNode() const { return (flags >> 14) & 1; }
    BSFadeNode* GetFadeNode()
    {
        return IsFadeNode() ? AsFadeNode() : 0;
    }
private:
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    uint64_t flags;
};
class ShadowSceneNode {
public:
    static bool UpdateQueuedObjectLightingStart(NiAVObject* object, ShadowSceneNode* scene, bool update, bool queue);
    static bool UpdateQueuedObjectLightingStart(BSFadeNode* fadeNode, const ShadowSceneNode* scene, bool start, bool update, bool queue, bool force);
};

// src: PC_PDB_2019 0x142810d50
bool ShadowSceneNode::UpdateQueuedObjectLightingStart(NiAVObject* object, ShadowSceneNode* scene, bool update, bool queue)
{
    if (object)
        return UpdateQueuedObjectLightingStart(object->GetFadeNode(), scene, true, update, queue, false);
    return true;
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingStart_NiAVObject

// @f4 0x142811510
namespace ns_ShadowSceneNode_SetCloudSunLight {
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
namespace BSDeferredDecal {
class BSDFDecal;
}

// src: modding community (NiPointer layout)
template <class T>
class NiPointer {
    T* m_pObject;
};

// src: modding community (scene object layouts)
class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
    unsigned short m_usExtraDataSize;
    unsigned short m_usMaxSize;
};

class NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    unsigned int m_uFlags;
    void* m_pUserData;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

private:

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiNode : public NiAVObject {
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(NiNode) == 0x140, "NiNode layout");

// src: PDB 1.10.155 (light colors)
class NiColor {
public:
    float r;
    float g;
    float b;
};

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

// @f4 0x142811650
namespace ns_ShadowSceneNode_SetLocalSunLight {
// src: PC_PDB_2019 0x142811650 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* BSLight_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void ShadowSceneNode_SetLocalSunLight(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* r0;
    uint8_t* r1;
    if ((*(uint64_t*)(self + 0x210) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x210))))(*(uint64_t*)(self + 0x210), 1);
        *(uint64_t*)(self + 0x210) = (uint64_t)0;
    }
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        r0 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x190, 0x10, true);
        if (((uint64_t)r0 != (uint64_t)0)) {
            r1 = BSLight_ctor(r0);
            v0 = r1;
            v1 = r1;
        } else {
            v0 = 0;
            v1 = 0;
        }
        *(uint64_t*)(self + 0x210) = (uint64_t)v1;
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(v1) + 0x10))(v1, a1);
        v2 = v1;
        v3 = a1;
    } else {
        v2 = 0;
        v3 = 0;
    }
}
}   // namespace ns_ShadowSceneNode_SetLocalSunLight

// @f4 0x142811700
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

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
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
    BSTArray<NiPointer<BSLight> > kActiveLights;   // 0x158
    BSTArray<NiPointer<BSLight> > kShadowLights;   // 0x170
};

// The scene's light (active or shadow-casting) for the light; null when it has none.
// src: PC_PDB_2019 0x142811700
BSLight* ShadowSceneNode::GetLight(NiLight* apLight)
{
    for (BSTArray<NiPointer<BSLight> >::const_iterator it = kActiveLights.begin(), itEnd = kActiveLights.end(); it != itEnd; ++it)
    {
        BSLight* pLight = *it;
        if (pLight && pLight->spLight == apLight)
            return pLight;
    }
    for (BSTArray<NiPointer<BSLight> >::const_iterator it = kShadowLights.begin(), itEnd = kShadowLights.end(); it != itEnd; ++it)
    {
        BSLight* pLight = *it;
        if (pLight && pLight->spLight == apLight)
            return pLight;
    }
    return 0;
}
}   // namespace ns_ShadowSceneNode_GetLight_NiLight

// @f4 0x142811790
namespace ns_ShadowSceneNode_GetQueuedLight {
class NiLight;  // src: RTTI

struct SceneLight  // src: reasoned name for the light record stored in the scene array
{
    std::aligned_storage<0xB8, 8>::type precedingFields;
    NiLight* light;
};

struct SceneLights  // src: reasoned name for the owner of the light array
{
    std::aligned_storage<0x1A0, 8>::type precedingFields;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase lights;

    SceneLight* ShadowSceneNode_GetQueuedLight(const NiLight* light) const;
};

// src: reasoned as a lookup by the underlying light pointer
SceneLight* SceneLights::ShadowSceneNode_GetQueuedLight(const NiLight* light) const
{
    SceneLight** end = nullptr;
    SceneLight** current = nullptr;
    if (lights.size != 0) {
        current = static_cast<SceneLight**>(allocator.data);
    }
    if (lights.size != 0) {
        end = static_cast<SceneLight**>(allocator.data) + lights.size;
    }

    while (current != end) {
        SceneLight* entry = *current;
        if (entry && entry->light == light) {
            return entry;
        }
        ++current;
    }

    return nullptr;
}
}   // namespace ns_ShadowSceneNode_GetQueuedLight

// @f4 0x1428117e0
namespace ns_ShadowSceneNode_GetLight_uint {
// ShadowSceneNode_GetLight_uint: returns entry a_index of the pointer array whose data is at +0x158.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    void**   data;  // 158

    void* ShadowSceneNode_GetLight_uint(uint32_t a_index);
};

void* Object::ShadowSceneNode_GetLight_uint(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace ns_ShadowSceneNode_GetLight_uint

// @f4 0x142811800
namespace ns_ShadowSceneNode_GetShadowLight {
// ShadowSceneNode_GetShadowLight: returns entry a_index of the pointer array whose data is at +0x170.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void**   data;  // 170

    void* ShadowSceneNode_GetShadowLight(uint32_t a_index);
};

void* Object::ShadowSceneNode_GetShadowLight(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace ns_ShadowSceneNode_GetShadowLight

// @f4 0x142811820
namespace ns_ShadowSceneNode_GetAmbientLight {
// ShadowSceneNode_GetAmbientLight: returns entry a_index of the pointer array whose data is at +0x188.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    void**   data;  // 188

    void* ShadowSceneNode_GetAmbientLight(uint32_t a_index);
};

void* Object::ShadowSceneNode_GetAmbientLight(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace ns_ShadowSceneNode_GetAmbientLight

// @f4 0x142811c00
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
    LightArray lights;
};

uint16_t ShadowSceneNode_GetActiveLightCount(ShadowSceneNode* self)
{
    uint16_t count = 0;
    NiLight** it = self->lights.begin();
    NiLight** end = self->lights.end();
    while (it != end) {
        NiLight* light = *it;
        if (!light || light->lightType == 0xff || light->disabled != 0) {
            ++it;
            continue;
        }
        ++count;
        ++it;
    }
    return count;
}
}   // namespace ns_ShadowSceneNode_GetActiveLightCount

// @f4 0x142811c60
namespace ns_ShadowSceneNode_SetShadowAccumFlag {
struct Item {
    char pad00[0x1b0];
    uint32_t slot;  // 1B0
};
struct Object {
    char pad00[0x240];
    Item** items;  // 240
};

// Sets count slots from first to the item, marking the items they held (other than it) unassigned (0xff).
void ShadowSceneNode_SetShadowAccumFlag(Object* object, Item* item, uint32_t first, uint32_t count)
{
    for (uint32_t i = first; i < first + count; ++i) {
        Item* old = object->items[i];
        if (old && old != item) {
            old->slot = 0xFF;
        }
        object->items[i] = item;
    }
}
}   // namespace ns_ShadowSceneNode_SetShadowAccumFlag

// @f4 0x142811cc0
namespace ns_ShadowSceneNode_GetShadowLightForAccumIndex {
// ShadowSceneNode_GetShadowLightForAccumIndex: returns entry a_index of the pointer array whose data is at +0x240.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    void**   data;  // 240

    void* ShadowSceneNode_GetShadowLightForAccumIndex(uint32_t a_index);
};

void* Object::ShadowSceneNode_GetShadowLightForAccumIndex(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace ns_ShadowSceneNode_GetShadowLightForAccumIndex

// @f4 0x142811ce0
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

// @f4 0x142811d30
namespace ns_ShadowSceneNode_GetShadowAccumCount {
class BSShadowLight;

struct LightArray
{
    BSShadowLight** data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    BSShadowLight** begin() { return size == 0 ? 0 : data; }
    BSShadowLight** end() { return size == 0 ? 0 : data + size; }
};

class ShadowSceneNode
{
public:
    unsigned int GetShadowAccumCount();

    char pad00[0x240];
    LightArray lShadowLightAccum;     // 0x240
};

// src: PC_PDB_2019 0x142811d30
unsigned int ShadowSceneNode::GetShadowAccumCount()
{
    unsigned int count = 0;
    BSShadowLight* previous = 0;
    BSShadowLight** it = lShadowLightAccum.begin();
    BSShadowLight** last = lShadowLightAccum.end();
    for (; it != last; ++it)
    {
        BSShadowLight* light = *it;
        if (light && light != previous)
        {
            ++count;
            previous = light;
        }
    }
    return count;
}
}   // namespace ns_ShadowSceneNode_GetShadowAccumCount

// @f4 0x142811d90
namespace ns_ShadowSceneNode_IsShadowLightActive {
class NiLight;

class BSShadowLight
{
public:
    char pad00[0xb8];
    NiLight* pLight;        // 0xb8
};

struct ShadowLightAccum
{
    BSShadowLight** data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    BSShadowLight** begin() { return size == 0 ? 0 : data; }
    BSShadowLight** end() { return size == 0 ? 0 : data + size; }
};

class ShadowSceneNode
{
public:
    bool IsShadowLightActive(NiLight* apLight);

    char pad00[0x240];
    ShadowLightAccum lShadowLightAccum;   // 0x240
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

// @f4 0x142811de0
namespace ns_ShadowSceneNode_FindAndCullLight {
// Reasoned: does the work only when given an object.
struct ShadowSceneNode_FindAndCullLight_Owner
{
    void ShadowSceneNode_FindAndCullLightRecurse(void* object);
    void ShadowSceneNode_FindAndCullLight(void* object);
};

void ShadowSceneNode_FindAndCullLight_Owner::ShadowSceneNode_FindAndCullLight(void* object)
{
    if (object)
        ShadowSceneNode_FindAndCullLightRecurse(object);
}
}   // namespace ns_ShadowSceneNode_FindAndCullLight

// @f4 0x142811e00
namespace ns_ShadowSceneNode_EnableTestLight {
// Does nothing (an empty override or callback).
void ShadowSceneNode_EnableTestLight()
{
}
}   // namespace ns_ShadowSceneNode_EnableTestLight

// @f4 0x142811e10
namespace ns_ShadowSceneNode_ClearVisibilityData {
void ShadowSceneNode_ClearVisibilityData(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x238) = 0;
}
}   // namespace ns_ShadowSceneNode_ClearVisibilityData

// @f4 0x1428126c0
namespace ns_ShadowSceneNode_BuildSharedCompoundFrustum {
// src: PC_PDB_2019 0x1428126c0

class NiCamera;
class BSMultiBoundRoom;
class BSPortalSharedNode;
class BSCompoundFrustum;
class BSPortalGraphEntry;
class BSCullingProcess;
class BSPortal;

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

class BSCompoundFrustum {
public:
    char base[0xc4];
    int32_t iFreeOp;
    char tail[0x8];
};

class BSPortalGraphEntry {
public:
    char base[0x68];
    BSCompoundFrustum defaultFrustum;
    bool bDefaultFlag;
    char tail[0x7];
};

class BSCullingProcess {
public:
    char base[0x18];
    NiCamera* pkCamera;
    char gap[0x130];
    BSPortalGraphEntry* pPortalGraphEntry;
};

class BSPortal {
public:
    char base[0x130];
    BSMultiBoundRoom* pMultiBoundRoom[2];
    BSPortalSharedNode* spSharedGeometry;
};

class ShadowSceneNode {
public:
    BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal);
};

BSCompoundFrustum* ShadowSceneNode::BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal)
{
    ThreadGuard guard;

    BSPortalGraphEntry* entry = apCullingProcess->pPortalGraphEntry;
    NiCamera* camera = apCullingProcess->pkCamera;

    BSCompoundFrustum* shared = BSPortalGraphEntry_GetVisibilityFromMap(entry, apPortal->spSharedGeometry);
    if (shared) {
        BSCompoundFrustum_SetCamera(shared, apCullingProcess->pkCamera);
    } else {
        shared = BSCompoundFrustum_Allocate();
        BSCompoundFrustum_SetCamera(shared, apCullingProcess->pkCamera);
        BSPortalGraphEntry_AddVisibilityToMap(entry, apPortal->spSharedGeometry, shared);
    }

    BSMultiBoundRoom* room0 = apPortal->pMultiBoundRoom[0];
    BSMultiBoundRoom* room1 = apPortal->pMultiBoundRoom[1];
    BSCompoundFrustum* frustum0 = room0 ? BSPortalGraphEntry_GetVisibilityFromMap(entry, room0) : &entry->defaultFrustum;
    BSCompoundFrustum* frustum1 = room1 ? BSPortalGraphEntry_GetVisibilityFromMap(entry, room1) : &entry->defaultFrustum;

    bool b0 = room0 ? (frustum0 != nullptr) : entry->bDefaultFlag;
    bool b1 = room1 ? (frustum1 != nullptr) : entry->bDefaultFlag;
    bool bValid0 = room0 ? (b0 && frustum0->iFreeOp != 0) : (entry->defaultFrustum.iFreeOp == 0);
    bool bValid1 = room1 ? (b1 && frustum1->iFreeOp != 0) : (entry->defaultFrustum.iFreeOp == 0);

    BSCompoundFrustum_SetCamera(shared, camera);

    if ((!b0 || frustum0->iFreeOp != 0) && (!b1 || frustum1->iFreeOp != 0)) {
        if (bValid0) {
            if (!bValid1) {
                BSCompoundFrustum_AddCompoundFrustum(shared, frustum0);
            } else {
                BSCompoundFrustum_StartGroupUnion(shared);
                BSCompoundFrustum_AddCompoundFrustum(shared, frustum0);
                BSCompoundFrustum_AddCompoundFrustum(shared, frustum1);
                BSCompoundFrustum_EndGroup(shared);
            }
        } else if (bValid1) {
            BSCompoundFrustum_AddCompoundFrustum(shared, frustum1);
        }
        BSCompoundFrustum_RemoveEmptyGroups(shared);
        BSCompoundFrustum_PrethreadOpList(shared);
    }

    return shared;
}
}   // namespace ns_ShadowSceneNode_BuildSharedCompoundFrustum

// @f4 0x142812a10
namespace ns_ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode {
extern float BSShaderManager_St_fTimerValues_4;
struct Inner {
    char pad00[0x18];
    void* value;  // 18
};
struct Object {
    char pad00[0x140];
    Inner* inner;  // 140
    char pad148[4];
    float scale;             // 14C
};
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(void* context, void* value);

// Runs ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape on the inner object's value and resets the scale from the global at 0x146721ba8.
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(void* context, Object* object)
{
    ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(context, object->inner->value);
    object->scale = BSShaderManager_St_fTimerValues_4;
}
}   // namespace ns_ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode

// @f4 0x142812a50
namespace ns_ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape {
// src: PC_PDB_2019 0x142812a50

class NiFrustum
{
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};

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
    int iType;                         // 0x50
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
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11();
    virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Unk28(); virtual void Unk29(); virtual void Unk30(); virtual void Unk31();
    virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43();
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
    int eResult = apMultiboundShape->kCullResult;
    bool bForceVisible = akCuller.kCullMode == 1 || akCuller.kCullMode == 3;
    if (bForceVisible)
    {
        eResult = 1;
    }
    else if (eResult == 0)
    {
        unsigned int uiActivePlanes = akCuller.m_uiActivePlanes;
        bool bVisible = apMultiboundShape->WithinFrustum(&akCuller.m_kFrustum);
        eResult = bVisible ? 1 : 2;
        if (bVisible && pBSPortalGraph)
        {
            eResult = 1;
            NiTListItem<BSOcclusionShape*>* kPos = pBSPortalGraph->kOccluders.GetHeadPos();
            while (kPos)
            {
                BSOcclusionShape* pOccluder = pBSPortalGraph->kOccluders.GetNext(kPos);
                if (pOccluder && pOccluder->iType == 1
                    && !apMultiboundShape->VisibleAgainstActiveOccluders(akViewPoint, akCuller, pOccluder))
                {
                    eResult = 2;
                    break;
                }
            }
        }
        akCuller.m_uiActivePlanes = uiActivePlanes;
    }
    apMultiboundShape->kCullResult = eResult;
}
}   // namespace ns_ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape

// @f4 0x142813310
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
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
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
class BSCullingProcess;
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

// @f4 0x142813780
namespace ns_ShadowSceneNode_RemoveQueuedObject {
class BSFadeNode;
class NiNode;

class BSShaderPropertyLightData
{
public:
    void RemoveFromLights(BSFadeNode* apNode) throw();
};

class BSFadeNode
{
public:
    char pad00[0x140];
    BSShaderPropertyLightData kLightData;      // 0x140
};

class NiAVObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode* AsNode();           // 0x20
    virtual void Slot05();
    virtual BSFadeNode* AsFadeNode();   // 0x30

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
        BSFadeNode* pFadeNode = apObject->AsFadeNode();
        if (pFadeNode)
        {
            pFadeNode->kLightData.RemoveFromLights(pFadeNode);
            return;
        }
    }
    NiNode* pNode = apObject->AsNode();
    if (pNode)
        RemoveObjectRecurse(pNode);
}
}   // namespace ns_ShadowSceneNode_RemoveQueuedObject

// @f4 0x1428137f0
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

struct NiPointerNiAVObject
{
    NiAVObject *m_pObject;
}; // src: PDB 1.10.155

struct NiAVObject
{
    NiAVObject_vtbl *m_pVtbl;              // 0x000
    char cPad008[0x100];                   // 0x008
    uint64_t uiFlags;                      // 0x108
    char cPad110[0x18];                    // 0x110
    NiPointerNiAVObject *m_pChildrenBase;  // 0x128
    uint16_t m_usMaxSize;                  // 0x130
    uint16_t m_usSize;                     // 0x132
    uint16_t m_usESize;                    // 0x134
    uint16_t m_usGrowBy;                   // 0x136
}; // src: PDB 1.10.155

struct NiNode : NiAVObject
{
    uint32_t uiDirtyState;    // 0x138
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
    BSTArrayBSLight *m_pLights;  // 0x0c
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
        NiAVObject *pObject = apNode->m_pChildrenBase[i].m_pObject;
        if (pObject != nullptr)
        {
            NiAVObject *pNode = pObject->m_pVtbl->IsNode_2(pObject);
            if (pNode != nullptr)
                RemoveObjectRecurse((BSFadeNode *)pNode);
        }
    }
}
}   // namespace ns_ShadowSceneNode_RemoveObjectRecurse

// @f4 0x1428138a0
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
    NiAVObject** m_pData;       // 0x128
    uint16_t m_usCapacity;      // 0x130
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
    uint32_t count = apNode->m_usSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiAVObject* child = apNode->m_pData[i];
        if (child)
        {
            NiLight* light = child->GetAsNiLight();
            if (light)
            {
                light->SetCulled(abCull);
                if (abRemove)
                    RemoveLight(light);
            }
            else
            {
                NiNode* node = child->GetAsNiNode();
                if (node)
                    FindAndCullLightRecurse(node, abCull, abRemove);
            }
        }
    }
}
}   // namespace ns_ShadowSceneNode_FindAndCullLightRecurse

// @f4 0x142813990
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
struct RenderMatrix {
  Vector4 rows[4];
  void fromAxes(const Axis3 &axis0, const Axis3 &axis1, const Axis3 &axis2) {
    rows[0].set(axis2.x, axis1.x, axis0.x, 0.f);
    rows[1].set(axis2.y, axis1.y, axis0.y, 0.f);
    rows[2].set(axis2.z, axis1.z, axis0.z, 0.f);
    _mm_store_ps(&rows[3].x, _mm_load_ps(&xmm_3f800000000000000000000000000000.x));
  }
};
struct RenderTransform {
  char sceneState[0x70];
  Vector4 basis[3];
  Vector4 translation;
};
struct RenderView {
  char viewState[0x18];
  RenderTransform *transform;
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
struct RenderPass {
  char passState[0x158];
  RenderItems items;
  char passFlags[0x224 - 0x158 - sizeof(RenderItems)];
  bool disabled;
};
struct RenderContext {
  RenderPass *pass;
  RenderView **view;
  unsigned *result;
  bool *enabled;
  unsigned *processed;
  unsigned *minimum;
  Vector4 *translation;
  Vector4 *basis;
  int ShadowSceneNode_lambda_024759aa_operator_call(RenderItem **item, bool &remove);
};
extern unsigned iTiledLightingMinLights_uValue_str;
extern bool bComputeShaderDeferredTiledLighting_uValue_str;

extern void DrawWorld_SetDoTiledLighting(bool);

unsigned ShadowSceneNode_UpdateLightList(RenderPass *pass, RenderItems &items, RenderView *view) {
  unsigned result = 0;
  bool enabled;
  Vector4 translation;
  RenderMatrix matrix;
  if (view) {
    _mm_store_ps(&translation.x, _mm_load_ps(&view->transform->translation.x));
    const Vector4 *source = view->transform->basis;
    matrix.fromAxes(Axis3(source[0].x, source[0].y, source[0].z),
                    Axis3(source[1].x, source[1].y, source[1].z),
                    Axis3(source[2].x, source[2].y, source[2].z));
  }
  unsigned threshold = iTiledLightingMinLights_uValue_str;
  bool primary = &items == &pass->items && !pass->disabled;
  enabled = bComputeShaderDeferredTiledLighting_uValue_str && items.count.size >= threshold && primary;
  unsigned processed = 0, minimum = 625;
  RenderContext context = {pass,       &view,    &result,      &enabled,
                           &processed, &minimum, &translation, matrix.rows};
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
  if (primary)
    DrawWorld_SetDoTiledLighting(enabled && processed >= threshold);
  return result;
}
}   // namespace ns_ShadowSceneNode_UpdateLightList

// @f4 0x142813ce0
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
  unsigned refCount;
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
  void *pPortalGraph;
  char portalState[0x158 - 0x140];
  void *spGoboTexture;
  char runtimeState[0x172 - 0x160];
  bool bDynamicLight;
  char flags[5];
  bool bSpecular, bAttenuationOnly, bIgnoreRoughness, bIgnoreRim;
  unsigned shadowFlags, kShape;
};
class ShadowSceneNode {
public:
  char node[0x238];
  void *pBSPortalGraph;
};
class NiCullingProcess;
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
  ShadowSceneNode *scene;
  NiCullingProcess *&culler;
  unsigned &numVisible;
  const bool &tiled;
  unsigned &numTiled;
  const unsigned &maxTiled;
  const __m128 &eye;
  const ViewTransform &view;
  unsigned operator()(BSLight *const &pscenelight, bool &abRemove) const;
};
// ShadowSceneNode::UpdateLightList,
// <lambda_024759aa3974c863099415bbd0383369>::operator(). src: PC_PDB_2019
// 0x142813ce0
unsigned UpdateLightListVisitor::operator()(BSLight *const &pscenelight,
                                            bool &abRemove) const {
  if (pscenelight) {
    NiAVObject *source = pscenelight->spLight;
    if (!source || source->refCount == 1) {
      if (pscenelight->pPortalGraph == scene->pBSPortalGraph &&
          scene->pBSPortalGraph)
        BSLight_RemoveFromPortalGraph(pscenelight);
      if (source) {
        BSPreCulledObjects_RemoveVisibilityCallBackForObj(source);
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, source);
      }
      abRemove = true;
    } else {
      if (pscenelight->bDynamicLight)
        ShadowSceneNode_UpdateQueuedDynamicLight(scene, pscenelight);
      if (culler && BSLight_TestFrustumCull(pscenelight, *culler) != 255) {
        ++numVisible;
        if (tiled && numTiled < maxTiled &&
            !pscenelight->methods->GetIsShadowLight(pscenelight) &&
            pscenelight->kShape == 2 && !pscenelight->spGoboTexture) {
          NiPointLight *light =
              static_cast<NiPointLight *>(pscenelight->spLight);
          NiPoint3 katt(light->m_fAtten0, light->m_fAtten1, light->m_fAtten2);
          NiPoint3 pos = view.project(_mm_sub_ps(light->worldPosition, eye));

          BSDFTiledLighting_AddLight(0, pos, light->m_kSpec.r,
                        light->GetDiffuseColor().Linearize() *
                            pscenelight->GetLODDimmer() * light->GetDimmer(),
                        katt, pscenelight->GetIgnoreRoughness(),
                        pscenelight->GetIgnoreRim(),
                        pscenelight->GetAttenuationOnly(),
                        pscenelight->GetSpecular());
          pscenelight->usFrustumCull = 254;
          ++numTiled;
        }
      }
    }
  }
  return 1;
}
}   // namespace ns_ShadowSceneNode_lambda_024759aa_operator_call

// @f4 0x142814010
namespace ns_AddToAccumArray {
// src: PC_PDB_2019 0x142814010 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

void AddToAccumArray(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint32_t t0;
    uint32_t r1;
    t0 = *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
    *(uint64_t*)((uint8_t*)l18 + 0x8) = a0;
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    r1 = BSTArrayBase_AddUninitialized((uint8_t*)(a0 + (uint64_t)0x10), ((uint8_t*)l18), t0, 8);
    if ((r1 != 0xffffffffu)) {
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)a0) + ((uint64_t)r1 * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)a0) + ((uint64_t)r1 * (uint64_t)8))) = a1;
            if ((a1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)a1 + 0x8));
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
}   // namespace ns_AddToAccumArray

// @f4 0x1428140a0
namespace ns_CompareLightLum {
struct QueuedObject
{
    void* object;
    float priority;
};

// qsort comparison of the queued objects of ShadowSceneNode::UpdateQueuedObjectLightingStart: highest value first.
int CompareLightLum(const void* left, const void* right)
{
    float leftPriority = static_cast<const QueuedObject*>(left)->priority;
    float rightPriority = static_cast<const QueuedObject*>(right)->priority;
    if (leftPriority > rightPriority)
        return -1;
    return rightPriority > leftPriority;
}
}   // namespace ns_CompareLightLum

// @f4 0x142814180
namespace ns_ShadowSceneNode_lambda_59a0ba7f_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ShadowSceneNode_lambda_59a0ba7f_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ShadowSceneNode_lambda_59a0ba7f_operator_call

// @f4 0x142814210
namespace ns_ShadowSceneNode_lambda_79393ea8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ShadowSceneNode_lambda_79393ea8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_ShadowSceneNode_lambda_79393ea8_operator_call

// @f4 0x142814230
namespace ns_ShadowSceneNode_lambda_79393ea8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ShadowSceneNode_lambda_79393ea8_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_ShadowSceneNode_lambda_79393ea8_helper_func_cdecl

// @f4 0x142814260
namespace ns_BSTArray_Add_BSDeferredDecal {
// An object counted by reference (the count at +8).
struct CountedObject
{
	void* vtable;
	volatile long refCount;
};

// A counting pointer to it: taking the pointer adds a reference.
struct CountedPointer
{
	CountedObject* object;

	CountedPointer(CountedObject* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement(&object->refCount);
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
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer));
	if (index != 0xFFFFFFFF)
		new (static_cast<CountedPointer*>(allocator.data) + index) CountedPointer(a_object);
	return index;
}
}   // namespace ns_BSTArray_Add_BSDeferredDecal

// @f4 0x1428142d0
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add_BSLight {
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
unsigned int BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add_BSLight(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add_BSLight

// @f4 0x142814340
namespace ns_BSTArray_Add_BSPortalSharedNode {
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
unsigned int BSTArray_Add_BSPortalSharedNode(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPortalSharedNode

// @f4 0x142814520
namespace ns_AddFadeNodeHelper_1 {
void BSLight_AddFadeNodeLocked(void*, void*);
uint8_t BSDynamicObjectQueryManager_QEnabled();
uint8_t BSDynamicObjectQueryManager_QActive();
void BSDynamicObjectQueryManager_AddFadeNodeToLight(void*, void*);

void AddFadeNodeHelper_1(void* object, void* object2)
{
    if (BSDynamicObjectQueryManager_QEnabled() != 0) {
        if (BSDynamicObjectQueryManager_QActive() != 0) {
            BSDynamicObjectQueryManager_AddFadeNodeToLight(object, object2);
            return;
        }
    }
    BSLight_AddFadeNodeLocked(object, object2);
}
}   // namespace ns_AddFadeNodeHelper_1

// @f4 0x142814570
namespace ns_AddFadeNodeHelper_0 {
extern "C" bool BSDynamicObjectQueryManager_QEnabled();
extern "C" bool BSDynamicObjectQueryManager_QActive();
extern "C" void BSDynamicObjectQueryManager_AddFadeNodeToLight(void* first, void* second);
extern "C" void BSLight_AddFadeNode(void* first, void* second);

// Resolves a combined check: only when both gates pass is the accept path taken.
// src: reasoned name from the call graph in the executable
void PassesCombinedCheck(void* first, void* second) {
    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive()) {
        BSDynamicObjectQueryManager_AddFadeNodeToLight(first, second);
        return;
    }
    BSLight_AddFadeNode(first, second);
}
}   // namespace ns_AddFadeNodeHelper_0

// @f4 0x142814b20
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
uint32_t Find(BSLightPtrArray& array, BSLight*& key, uint32_t start, BSLightEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSLight**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSLight_ArrayEqualFunctor

// @f4 0x142814b70
namespace ns_Find_BSLight_BSTArrayHeapAllocator_BSLight {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSLightPtrArray& array, BSLight*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSLight**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSLight_BSTArrayHeapAllocator_BSLight

// @f4 0x142814bc0
namespace ns_Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMultiBoundNode_NiPointer_BSMultiBoundRoom

// @f4 0x142814c10
namespace ns_Find_BSMultiBoundNode_BSTArrayHeapAllocator_NiPointer_BSMultiBoundRoom {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSMultiBoundNode_BSTArrayHeapAllocator_NiPointer_BSMultiBoundRoom(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMultiBoundNode_BSTArrayHeapAllocator_NiPointer_BSMultiBoundRoom

// @f4 0x142814c60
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
uint32_t Find(BSPortalPtrArray& array, BSPortal*& key, uint32_t start, BSPortalEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSPortal**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPortal

// @f4 0x142814cb0
namespace ns_Find_BSPortal_BSTArrayHeapAllocator_BSPortal {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSPortalPtrArray& array, BSPortal*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSPortal**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPortal_BSTArrayHeapAllocator_BSPortal

// @f4 0x142814d00
namespace ns_Find_NiPointer_BSDeferredDecal_BSDFDecal_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_NiPointer_BSDeferredDecal_BSDFDecal_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_NiPointer_BSDeferredDecal_BSDFDecal_ArrayEqualFunctor

// @f4 0x142814d50
namespace ns_Find_NiPointer_BSDeferredDecal_BSDFDecal_BSTArray {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_NiPointer_BSDeferredDecal_BSDFDecal_BSTArray(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSDeferredDecal_BSDFDecal_BSTArray

// @f4 0x142814da0
namespace ns_Find_NiPointer_BSLight {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BSLight(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_BSLight(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSLight

// @f4 0x142814df0
namespace ns_Find_NiPointer_BSLight_BSTArrayHeapAllocator_NiPointer_BSLight {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_NiPointer_BSLight_BSTArrayHeapAllocator_NiPointer_BSLight(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSLight_BSTArrayHeapAllocator_NiPointer_BSLight

// @f4 0x142814e40
namespace ns_Find_BSPortalSharedNode {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BSPortalSharedNode(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_BSPortalSharedNode(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPortalSharedNode

// @f4 0x142814e90
namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_BSPortalSharedNode

// @f4 0x142815f20
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_1 {
struct BSLight;

// One step of the fade list: the light to process, followed by the engine's
// bookkeeping dword pair. Entries are walked in 16-byte steps and the walk
// stops at the first entry whose light is null.
struct FadeEntry
{
    BSLight* light;
    uint64_t unk08;
};

// The fading owner. flags at 0x108, spin lock at 0x140.
struct FadeOwner
{
    uint8_t pad000[0x108];
    uint64_t flags;
    uint8_t pad110[0x30];
    BSSpinLock lock;
};

void BSShaderPropertyLightData_FenceAllLights(BSSpinLock* lock);
void BSShaderPropertyLightData_RemoveFencedLights(BSSpinLock* lock, FadeOwner* owner);
bool BSDynamicObjectQueryManager_QEnabled();
bool BSDynamicObjectQueryManager_QActive();
void BSDynamicObjectQueryManager_AddFadeNodeToLight(BSLight* light, FadeOwner* owner);
void BSDynamicObjectQueryManager_RemoveFencedLights(FadeOwner* owner);
// BSLight_AddFadeNodeLocked = BSLight::AddFadeNodeLocked
void BSLight_AddFadeNodeLocked(BSLight* light, FadeOwner* owner);

bool ShadowSceneNode_UpdateQueuedObjectLightingListT_1(FadeOwner* self, FadeEntry* entries)
{
    BSShaderPropertyLightData_FenceAllLights(&self->lock);

    FadeEntry* entry = entries;
    BSLight* light = entry->light;
    while (light)
    {
        if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
            BSDynamicObjectQueryManager_AddFadeNodeToLight(light, self);
        else
            BSLight_AddFadeNodeLocked(light, self);

        ++entry;
        light = entry->light;
    }

    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
        BSDynamicObjectQueryManager_RemoveFencedLights(self);
    else
        BSShaderPropertyLightData_RemoveFencedLights(&self->lock, self);

    self->flags |= 0x40000000;
    return true;
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_1

// @f4 0x142815fe0
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_0 {
struct BSLight;

// One step of the fade list: the light to process, followed by the engine's
// bookkeeping dword pair. Entries are walked in 16-byte steps and the walk
// stops at the first entry whose light is null.
struct FadeEntry
{
    BSLight* light;
    uint64_t unk08;
};

// The fading owner. flags at 0x108, spin lock at 0x140.
struct FadeOwner
{
    uint8_t pad000[0x108];
    uint64_t flags;
    uint8_t pad110[0x30];
    BSSpinLock lock;
};

void BSShaderPropertyLightData_FenceAllLights(BSSpinLock* lock);
void BSShaderPropertyLightData_RemoveFencedLights(BSSpinLock* lock, FadeOwner* owner);
bool BSDynamicObjectQueryManager_QEnabled();
bool BSDynamicObjectQueryManager_QActive();
void BSDynamicObjectQueryManager_AddFadeNodeToLight(BSLight* light, FadeOwner* owner);
void BSDynamicObjectQueryManager_RemoveFencedLights(FadeOwner* owner);
// BSLight_AddFadeNode = BSLight::AddFadeNodeLocked
void BSLight_AddFadeNode(BSLight* light, FadeOwner* owner);

bool ShadowSceneNode_UpdateQueuedObjectLightingListT_0(FadeOwner* self, FadeEntry* entries)
{
    BSShaderPropertyLightData_FenceAllLights(&self->lock);

    FadeEntry* entry = entries;
    BSLight* light = entry->light;
    while (light)
    {
        if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
            BSDynamicObjectQueryManager_AddFadeNodeToLight(light, self);
        else
            BSLight_AddFadeNode(light, self);

        ++entry;
        light = entry->light;
    }

    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
        BSDynamicObjectQueryManager_RemoveFencedLights(self);
    else
        BSShaderPropertyLightData_RemoveFencedLights(&self->lock, self);

    self->flags |= 0x40000000;
    return true;
}

}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingListT_0

// @f4 0x142816830
namespace ns_BSScrapArray_BSMultiBoundRoom_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_BSMultiBoundRoom_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_BSMultiBoundRoom_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_BSMultiBoundRoom_ctor

// @f4 0x142816860
namespace ns_BSScrapArray_BSPortal_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_BSPortal_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_BSPortal_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_BSPortal_ctor

// @f4 0x142816890
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_ctor

// @f4 0x1428168c0
namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSTArray_BSPortal_BSScrapArrayAllocator_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSTArray_BSPortal_BSScrapArrayAllocator_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_ctor

// @f4 0x1428168f0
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

// @f4 0x142816910
namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_ctor {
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
}   // namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_ctor

// @f4 0x142816930
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_uint {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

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
PointerEntryArray* BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_uint

// @f4 0x142816990
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_ShadowSceneNode {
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
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_ctor_ShadowSceneNode

// @f4 0x142816a30
namespace ns_BSScrapArray_BSMultiBoundRoom_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSMultiBoundRoom_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSMultiBoundRoom_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSMultiBoundRoom_dtor

// @f4 0x142816a60
namespace ns_BSScrapArray_BSPortal_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPortal_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPortal_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPortal_dtor

// @f4 0x142816a90
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_dtor

// @f4 0x142816ac0
namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPortal_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSPortal_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_dtor

// @f4 0x142816af0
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

// @f4 0x142816b30
namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_dtor {
struct Counted
{
    virtual ~Counted();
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
        Counted** element = static_cast<Counted**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
            Counted* object = *element;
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

// @f4 0x142816ba0
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor {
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

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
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
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_dtor

// @f4 0x142816c70
namespace ns_BSLight_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSLight_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_BSLight_operator_new

// @f4 0x142816cc0
namespace ns_BSShadowDirectionalLight_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSShadowDirectionalLight_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_BSShadowDirectionalLight_operator_new

// @f4 0x142816d10
namespace ns_BSDeferredDecal_BSDFDecal_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSDeferredDecal_BSDFDecal_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_operator_delete

// @f4 0x142816d60
namespace ns_NiPointer_BSMultiBoundRoom_operator_assign_ShadowSceneNode {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSMultiBoundRoom_operator_assign_ShadowSceneNode(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace ns_NiPointer_BSMultiBoundRoom_operator_assign_ShadowSceneNode

// @f4 0x142816f60
namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_scalar_deleting_dtor {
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

void* NiPointer_BSDeferredDecal_BSDFDecal_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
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

void* NiPointer_BSLight_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSLight_scalar_deleting_dtor

// @f4 0x142817040
namespace ns_BSDeferredDecal_BSDFDecal_scalar_deleting_dtor {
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
}   // namespace ns_BSDeferredDecal_BSDFDecal_scalar_deleting_dtor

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

// @f4 0x142817100
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Add {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSLight* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSLightPtrArray::Add(BSLight* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSLight*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSLight**>(data)[index]) BSLight*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Add

// @f4 0x142817160
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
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
uint32_t ScrapPointerArray::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode(void* const& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
    new (&static_cast<void**>(data)[index]) void*(a_item);
    return index;
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode

// @f4 0x1428171c0
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode_2 {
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
uint32_t BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode_2(ScrapPointerArray* array, void* const& value)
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
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Add_ShadowSceneNode_2

// @f4 0x142817220
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSPortal_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSPortal_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Add

// @f4 0x142817280
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class BSLight : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct BSLightNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSLight>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSLightNiPtrArray::Add(const NiPointer<BSLight>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSLight>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSLight>*>(data)[index]) NiPointer<BSLight>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Add

// @f4 0x1428172f0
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

// @f4 0x142817330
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

// @f4 0x142817370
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

// @f4 0x1428173b0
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

// @f4 0x1428173f0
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

// @f4 0x142817430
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

// @f4 0x142817470
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Clear {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMultiBoundNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Clear

// @f4 0x1428174a0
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

void NiCamera::BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Clear

// @f4 0x1428174d0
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

void NiCamera::BSTArray_BSPortal_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPortal_BSScrapArrayAllocator_Clear

// @f4 0x142817500
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Clear {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPortalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Clear

// @f4 0x142817530
namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_Clear {
struct BSShadowLight;  // BSShadowLight

// BSTArray<BSShadowLight*, BSTArrayHeapAllocator>
struct BSShadowLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSShadowLightPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_Clear

// @f4 0x142817560
namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear {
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
    void BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear(bool freeMem) {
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
}   // namespace ns_BSTArray_NiPointer_BSDeferredDecal_BSDFDecal_BSTArrayHeapAllocator_Clear

// @f4 0x1428175e0
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear {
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
    void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear(bool freeMem) {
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
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Clear

// @f4 0x1428176c0
namespace ns_BSTArray_DestructItems_BSDeferredDecal {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_BSDeferredDecal(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSDeferredDecal

// @f4 0x142817710
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_DestructItems

// @f4 0x142817800
namespace ns_ShadowSceneNode_GetRTTI {
struct NiRTTI;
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

// @f4 0x142817810
namespace ns_NiDirectionalLight_GetWorldDirection {
struct Obj { char m_pad[1]; };
Obj* NiDirectionalLight_GetWorldDirection(Obj* self) { return (Obj*)((char*)self + 0x170); }
}   // namespace ns_NiDirectionalLight_GetWorldDirection

// @f4 0x142817820
namespace ns_NiPointLight_GetWorldLocation {
struct Obj { char m_pad[1]; };
Obj* NiPointLight_GetWorldLocation(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace ns_NiPointLight_GetWorldLocation

// @f4 0x142817830
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_InitialReserve

// @f4 0x142817880
namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode {
class Object {
public:
    virtual void* Get();  // slot 0
};

// True when slot 0 returns the given pointer.
bool NiCullingProcess_IsExactKindOf_ShadowSceneNode(Object* object, void* expected)
{
    return object->Get() == expected;
}
}   // namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode

// @f4 0x1428178a0
namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode_2 {
class Object {
public:
    virtual void* Get();  // slot 0
};

// True when the other object exists and slot 0 returns this one.
bool NiCullingProcess_IsExactKindOf_ShadowSceneNode_2(void* self, Object* other)
{
    if (!other) {
        return false;
    }
    return other->Get() == self;
}
}   // namespace ns_NiCullingProcess_IsExactKindOf_ShadowSceneNode_2

// @f4 0x1428178d0
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_MoveItems {
struct BSMultiBoundNode;  // BSMultiBoundNode

// BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>
struct BSMultiBoundNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSMultiBoundNodePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSMultiBoundNode*));
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x142817900
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_MoveItems {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_MoveItems

// @f4 0x142817930
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_MoveItems {
struct BSPortal;  // BSPortal

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPortalPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSPortal*));
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_MoveItems

// @f4 0x142817960
namespace ns_BSTArray_MoveItems_BSDeferredDecal {
struct NiPointerBSDeferredDecal_BSDFDecal;  // NiPointer<BSDeferredDecal::BSDFDecal>

// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>
struct NiPointerBSDeferredDecal_BSDFDecalArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSDeferredDecal_BSDFDecalArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSDeferredDecal::BSDFDecal>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSDeferredDecal

// @f4 0x142817990
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSLight;  // NiPointer<BSLight>

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLightArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSLight>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_MoveItems

// @f4 0x142817b30
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Remove {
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
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Remove

// @f4 0x142817b90
namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Remove {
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
}   // namespace ns_BSTArray_BSMultiBoundRoom_BSScrapArrayAllocator_Remove

// @f4 0x142817c00
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Remove {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* data;             // +0x00
    uint32_t unk08;         // Q4 debt
    uint32_t unk0c;         // Q4 debt
    BSTArrayBase f10;       // +0x10 (size at +0x10)

    void BSTArray_BSPortal_BSTArrayHeapAllocator_Remove(uint32_t p2, uint32_t p3);
};

void Cls::BSTArray_BSPortal_BSTArrayHeapAllocator_Remove(uint32_t p2, uint32_t p3)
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
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_Remove

// @f4 0x142817c60
namespace ns_BSTArray_Remove_BSDeferredDecal {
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

// @f4 0x142817d40
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove {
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
class BSLight : public NiRefObject {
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

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x142817d40
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLightArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSLight>* items = (NiPointer<BSLight>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLight>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLight>* items = (NiPointer<BSLight>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSLight>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSLight>));
        size -= count;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove

// @f4 0x142817e20
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveAt {
// A reference-counted light pointer: the element of the light array.
struct LightPtr {
    void* pObject;
};

// A light array: its heap block, then the element count at offset 0x10.
struct LightArray {
    LightPtr* pBuffer;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t iSize;
};

// A position in the array.
struct LightIterator {
    const LightPtr* pCurrent;
};

// An element index, narrowed to 32 bits where it is used.
struct ArrayIndex {
    __int64 value;

    operator unsigned int() const { return (unsigned int)value; }
};

void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_Remove(LightArray* array, unsigned int index, unsigned int count);

// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the given position and writes the position of its successor to the result,
// or null when the array became empty, and returns that result.
LightIterator* BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveAt(LightArray* array, LightIterator* result, const LightIterator* aWhere)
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

// @f4 0x142817e90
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

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos)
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
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x142817f50
namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint {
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

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace ns_BSTArray_NiPointer_BSLight_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x142818210
namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSShadowLight_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSShadowLight_BSTArrayHeapAllocator_SetSize

// @f4 0x142b4b550
namespace ns_init_ShadowSceneNode_HEMISPHERE_FOV_RAD {
extern float DEG_TO_RAD_ShadowSceneNode;
extern float real_43340000;
extern float ShadowSceneNode_HEMISPHERE_FOV_RAD;

void init_ShadowSceneNode_HEMISPHERE_FOV_RAD()
{
	ShadowSceneNode_HEMISPHERE_FOV_RAD = real_43340000 * DEG_TO_RAD_ShadowSceneNode;
}
}   // namespace ns_init_ShadowSceneNode_HEMISPHERE_FOV_RAD

// @f4 0x142b4b570
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode();

void init_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ShadowSceneNode

// @f4 0x142b4b580
namespace ns_init_ShadowSceneNode_OMNI_FOV_RAD {
extern float DEG_TO_RAD_ShadowSceneNode;
extern float real_43b40000;
extern float ShadowSceneNode_OMNI_FOV_RAD;

void init_ShadowSceneNode_OMNI_FOV_RAD()
{
	ShadowSceneNode_OMNI_FOV_RAD = real_43b40000 * DEG_TO_RAD_ShadowSceneNode;
}
}   // namespace ns_init_ShadowSceneNode_OMNI_FOV_RAD

// @f4 0x142b4b5a0
namespace ns_init_ShadowSceneNode_ms_RTTI {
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
}   // namespace ns_init_ShadowSceneNode_ms_RTTI

// @f4 0x142b4b620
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
