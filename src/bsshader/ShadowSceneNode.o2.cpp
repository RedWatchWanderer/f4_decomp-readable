// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>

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
namespace ns_ShadowSceneNode_AddLight_NiLight_bool {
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
}   // namespace ns_ShadowSceneNode_AddLight_NiLight_bool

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

void BSTArray_Remove_ShadowSceneNode(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count);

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
        BSTArray_Remove_ShadowSceneNode(array, found, 1);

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

void ShadowSceneNode_RemoveLight_NiPointer_BSLight(Owner* self, Item** it, void* key);

struct Remove
{
    Owner* self;
    void* key;

    int operator()(Item** it)
    {
        if (*it && (*it)->key == key) {
            ShadowSceneNode_RemoveLight_NiPointer_BSLight(self, it, key);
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
