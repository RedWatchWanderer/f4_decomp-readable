// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <math.h>
#include "Setting.h"
#include <new>
#include <stdint.h>

// @f4 0x1412b6090
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UI3DSceneManager_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *ptr;
  static void Release(T *old) {
    if (old)
      old->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        rhs->IncRefCount();
      ptr = rhs;
      Release(old);
    }
    return *this;
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  ~BSTArray() {
    T *items = static_cast<T *>(data);
    if (items) {
      if (size) {
        size_t n = size;
        do {
          items->~T();
          ++items;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};
class BSLight : public NiRefObject {};
class NiNode;
class MenuLight {
public:
  float Color[3];
  NiPoint3 Location;
  float fRadius, fDimmerValue;
  NiPointer<BSLight> spLight;
  MenuLight *pNext;
  NiNode *pNode;
  bool bAttachedToNode;
  void ClearLights();
  void DeleteChildren() {
    if (pNext)
      pNext->DeleteChildren();
    delete pNext;
    pNext = 0;
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
class BSCullingProcess {
public:
  struct Methods {
    void *cullingMethods[24];
    void (*Destroy)(BSCullingProcess *, unsigned);
  } *methods;
};
class BSShaderAccumulator : public NiRefObject {};
class NiCamera : public NiRefObject {};
class ImageSpaceModifierInstance : public NiRefObject {};
class ShadowSceneNode : public NiRefObject {};
class UI3DSceneManager;
extern UI3DSceneManager *BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
template <class T> class BSTSingletonSDM {
public:
  ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = 0; }
};
enum INTERFACE_LIGHT_SCHEME { kNone, kSchemeCount = 8 };
class UI3DSceneManager : public BSTSingletonSDM<UI3DSceneManager> {
public:
  unsigned char singletonStorage;
  BSCullingProcess *p3dInterfaceCullingProcess;
  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;
  NiPointer<NiCamera> spUICamera;
  BSSpinLock ScenegraphLock;
  ShadowSceneNode *pShadowNode;
  NiNode *pSchemeParentNodesA[8];
  BSTArray<MenuLight *> LightingSchemes;
  INTERFACE_LIGHT_SCHEME eLightScheme;
  BSTArray<INTERFACE_LIGHT_SCHEME> LightSchemeStackA;
  BSTArray<NiPointer<ImageSpaceModifierInstance>> ImageSpaceMods;
  ~UI3DSceneManager() throw();
};
// src: PC_PDB_2019 0x1412b6090
UI3DSceneManager::~UI3DSceneManager() throw() {
  if (eLightScheme != kNone && LightingSchemes[eLightScheme])
    LightingSchemes[eLightScheme]->ClearLights();
  for (unsigned scheme = 0; scheme < kSchemeCount; ++scheme) {
    if (LightingSchemes[scheme])
      LightingSchemes[scheme]->DeleteChildren();
    delete LightingSchemes[scheme];
    LightingSchemes[scheme] = 0;
  }
  spUICamera = 0;
  delete pShadowNode;
  pShadowNode = 0;
  sp3dInterfaceAccum = 0;
  if (p3dInterfaceCullingProcess)
    p3dInterfaceCullingProcess->methods->Destroy(p3dInterfaceCullingProcess, 1);
}
}   // namespace ns_UI3DSceneManager_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412b6690
namespace ns_UI3DSceneManager_AttachChild {
extern const char str_LoadScreen01_0[];  // "LoadScreen01:0"

extern "C" void UI3DSceneManager_AttachChild_INTERFACE_LIGHT_SCHEME(void* pManager, void* apChild, int eLightScheme);
extern "C" void* BSFixedString_ctor_char(void* pString, const char* pValue);
extern "C" void BSFixedString_dtor(void* pString);
extern "C" void BSShaderProperty_SetFlagRecurse(void* pObject, int flag, bool bEnable, bool bOther, unsigned int count);
extern "C" void BSShaderUtil_ClearRenderPasses(void* pObject);

// src: PDB 1.10.155
struct UI3DSceneManager {
    char pad[0x88];
    int eLightScheme;
};

struct NiAVObject {
    void** vtable;
};

typedef NiAVObject* (*GetObjectByNameFn)(NiAVObject*, void*);

void UI3DSceneManager_AttachChild(UI3DSceneManager* pManager, NiAVObject* apNewChild)  // src: PDB 1.10.155 UI3DSceneManager::AttachChild
{
    UI3DSceneManager_AttachChild_INTERFACE_LIGHT_SCHEME(pManager, apNewChild, pManager->eLightScheme);

    void** vtable = apNewChild->vtable;
    BSFixedString name;
    void* pName = BSFixedString_ctor_char(&name, str_LoadScreen01_0);
    NiAVObject* foundChild = ((GetObjectByNameFn)vtable[0x170 / 8])(apNewChild, pName);
    BSFixedString_dtor(&name);

    if (foundChild != nullptr)
    {
        BSShaderProperty_SetFlagRecurse(foundChild, 0x37, true, false, 0x40);
        BSShaderUtil_ClearRenderPasses(foundChild);
    }
}
}   // namespace ns_UI3DSceneManager_AttachChild

// @f4 0x1412b67e0
namespace ns_UI3DSceneManager_DetachChild {
// The spin-lock entry point at 0x1400244d0 takes the lock pointer and a thread id.
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t threadId);

// src: RTTI / shared symbol map.  BSGeometry::UpdateShaderProperty().
class BSGeometry {
public:
    unsigned int UpdateShaderProperty();
};

// A render object whose virtual method at vtable slot 0x1e8 applies a geometry.
class RenderObject {
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual void Unk44() = 0;
    virtual void Unk45() = 0;
    virtual void Unk46() = 0;
    virtual void Unk47() = 0;
    virtual void Unk48() = 0;
    virtual void Unk49() = 0;
    virtual void Unk50() = 0;
    virtual void Unk51() = 0;
    virtual void Unk52() = 0;
    virtual void Unk53() = 0;
    virtual void Unk54() = 0;
    virtual void Unk55() = 0;
    virtual void Unk56() = 0;
    virtual void Unk57() = 0;
    virtual void Unk58() = 0;
    virtual void Unk59() = 0;
    virtual void Unk60() = 0;
    virtual void ApplyGeometry(BSGeometry* geometry) = 0;
};

// src: modding community (BSTriShape-derived render state container layout).
struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSSpinLock lock;              // 0x20
    uint64_t unk28;
    RenderObject* objects[8];     // 0x30
};

void UI3DSceneManager_DetachChild(Owner* self, BSGeometry* geometry, int index)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);

    geometry->UpdateShaderProperty();

    if (index >= 1 && index <= 7) {
        RenderObject* object = self->objects[index];
        object->ApplyGeometry(geometry);
    }

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_UI3DSceneManager_DetachChild

// @f4 0x1412b6940
namespace ns_UI3DSceneManager_PopLightScheme {
enum INTERFACE_LIGHT_SCHEME {
    kLightScheme_None = 0
};

class BSCullingProcess;
struct BSShaderAccumulator;
struct NiCamera;
struct ShadowSceneNode {
    void ProcessQueuedLights(BSCullingProcess* apCullingProcess);
};
struct NiNode;
struct MenuLight {
    void ClearLights();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
    T* data() { return static_cast<T*>(Allocator::data); }
    uint32_t size() const { return BSTArrayBase::size; }
    T& operator[](uint32_t index) { return data()[index]; }

    T* rbegin() {
        if (size() == 0) return 0;
        return &data()[size() - 1];
    }
    T* rend() {
        if (size() == 0) return 0;
        return data() - 1;
    }

    void erase(T* apItem) {
        T* pData = data();
        uint32_t idx = static_cast<uint32_t>(apItem - pData);
        if (BSTArrayBase::size == 1) {
            if (pData) {
                BSTArrayBase::size = 0;
            }
        } else {
            MoveItems(pData, idx, idx + 1, BSTArrayBase::size - idx - 1, sizeof(T));
            --BSTArrayBase::size;
        }
    }

    T& back() { return data()[size() - 1]; }
};

class UI3DSceneManager {
public:
    void PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);

    uint64_t unk00;
    BSCullingProcess* p3dInterfaceCullingProcess;
    BSShaderAccumulator* sp3dInterfaceAccum;
    NiCamera* spUICamera;
    BSSpinLock ScenegraphLock;
    ShadowSceneNode* pShadowNode;
    NiNode* pSchemeParentNodesA[8];
    BSTArray<MenuLight*, BSTArrayHeapAllocator> LightingSchemes;
    INTERFACE_LIGHT_SCHEME eLightScheme;
    uint32_t pad8c;
    BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator> LightSchemeStackA;
};

// src: PC_PDB_2019 0x1412b6940
void UI3DSceneManager::PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme) {
    INTERFACE_LIGHT_SCHEME eNewScheme = kLightScheme_None;

    for (INTERFACE_LIGHT_SCHEME* it = LightSchemeStackA.rbegin(); it != LightSchemeStackA.rend(); --it) {
        if (*it == aeScheme) {
            LightSchemeStackA.erase(it);
            break;
        }
    }

    if (LightSchemeStackA.size() > 0) {
        eNewScheme = LightSchemeStackA.back();
    }

    if (eLightScheme != kLightScheme_None) {
        MenuLight* pLight = LightingSchemes[eLightScheme];
        if (pLight) {
            pLight->ClearLights();
        }
    }

    pShadowNode->ProcessQueuedLights(p3dInterfaceCullingProcess);
    eLightScheme = eNewScheme;
}
}   // namespace ns_UI3DSceneManager_PopLightScheme

// @f4 0x1412b6bc0
namespace ns_UI3DSceneManager_RestoreCamera {
// src: PC_PDB_2019 0x1412b6bc0 (declaration types; members are read and written at byte offsets)

extern __m128 DirectX_g_XMIdentityR0;
extern __m128 DirectX_g_XMIdentityR1;
extern __m128 DirectX_g_XMIdentityR2;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void NiAVObject_Update(uint8_t*, uint8_t*);
void NiCamera_SetViewFrustum(uint8_t*, uint8_t*);

void UI3DSceneManager_RestoreCamera(uint8_t* self)
{
    uint64_t l28[4];
    uint64_t t0;
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    __m128 t10;
    __m128 t11;
    uint64_t t12;
    t0 = *(uint64_t*)(self + 0x18);
    if ((t0 != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x60) = *(uint32_t*)(self + 0xc0);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x64) = *(uint32_t*)(self + 0xc4);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x68) = *(uint32_t*)(self + 0xc8);
        t1 = *(float*)(self + 0xdc);
        t2 = *(float*)(self + 0xd8);
        t3 = *(float*)(self + 0xd4);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x30) = *(uint32_t*)(self + 0xd0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x34) = t3;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x38) = t2;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x3c) = t1;
        t4 = *(float*)(self + 0xe4);
        t5 = *(float*)(self + 0xe8);
        t6 = *(float*)(self + 0xec);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x40) = *(uint32_t*)(self + 0xe0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x44) = t4;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x48) = t5;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x4c) = t6;
        t7 = *(float*)(self + 0xf4);
        t8 = *(float*)(self + 0xf8);
        t9 = *(float*)(self + 0xfc);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x50) = *(uint32_t*)(self + 0xf0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x54) = t7;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x58) = t8;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x5c) = t9;
        NiCamera_SetViewFrustum((uint8_t*)t0, (self + 0x100));
        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l28 + 0x18) = 0;
        *(float*)(self + 0xc0) = NiPoint3_ZERO;
        *(float*)(self + 0xc4) = NiPoint3_ZERO_y;
        *(float*)(self + 0xc8) = NiPoint3_ZERO_z;
        t10 = DirectX_g_XMIdentityR1;
        t11 = DirectX_g_XMIdentityR2;
        *(__m128*)(self + 0xd0) = DirectX_g_XMIdentityR0;
        *(__m128*)(self + 0xe0) = t10;
        *(__m128*)(self + 0xf0) = t11;
        t12 = ((uint64_t*)(self + 0x18))[0];
        *(float*)((uint8_t*)l28) = 0.0f;
        NiAVObject_Update((uint8_t*)t12, ((uint8_t*)l28));
    }
}
}   // namespace ns_UI3DSceneManager_RestoreCamera

// @f4 0x1412b6d20
namespace ns_UI3DSceneManager_SetCameraPosition {
struct Object;
struct Arg1;
struct Type2_18;
struct Localm28;

struct Object
{
	char pad00[0x18];
	Type2_18* p18;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type2_18
{
	char pad00[0x60];
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

void NiAVObject_Update(Type2_18*, void*);

void UI3DSceneManager_SetCameraPosition(Object* apThis, Arg1* apArg1)
{
	Localm28 kLocalm28;
	Type2_18* v0 = apThis->p18;
	if (v0)
	{
	v0->u60 = apArg1->u0;
	v0->u64 = apArg1->u4;
	unsigned int v1 = apArg1->u8;
	v0->u68 = v1;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 0;
	kLocalm28.u18 = 0;
	kLocalm28.f0 = 0.0f;
	NiAVObject_Update(v0, &kLocalm28);
	}
}
}   // namespace ns_UI3DSceneManager_SetCameraPosition

// @f4 0x1412b6d70
namespace ns_UI3DSceneManager_SetCameraLookAt {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class NiUpdateData
{
public:
    float time;
    void* camera;
    void* unk;
    uint32_t flags;
    NiUpdateData() : time(0.0f), camera(0), unk(0), flags(0) {}
};

class NiAVObject
{
public:
    void Update(NiUpdateData& data);
};

class NiCamera : public NiAVObject
{
public:
    bool LookAtWorldPoint(const NiPoint3& akPoint, const NiPoint3& akUp);
};

class UI3DSceneManager
{
public:
    void SetCameraLookAt(const NiPoint3& akPos);

    char pad00[0x18];
    NiCamera* spUICamera;
};

// src: PC_PDB_2019 0x1412b6d70
void UI3DSceneManager::SetCameraLookAt(const NiPoint3& akPos)
{
    if (spUICamera)
    {
        NiPoint3 up(0.0f, 0.0f, 1.0f);
        spUICamera->LookAtWorldPoint(akPos, up);
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraLookAt

// @f4 0x1412b6de0
namespace ns_UI3DSceneManager_SetCameraRotate {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f, unsigned int auiFlags = 0)
        : fTime(afTime), pCamera(0), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraDataList;
};

class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);

    void* m_pkParent;
    NiTransform m_kLocal;
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class UI3DSceneManager
{
public:
    void SetCameraRotate(const NiMatrix3& akRot);

    void* unk00;
    void* p3dInterfaceCullingProcess;
    void* sp3dInterfaceAccum;
    NiPointer<NiCamera> spUICamera;
};

// src: PC_PDB_2019 0x1412b6de0
void UI3DSceneManager::SetCameraRotate(const NiMatrix3& akRot)
{
    if (spUICamera)
    {
        spUICamera->m_kLocal.m_Rotate = akRot;
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraRotate

// @f4 0x1412b6e90
namespace ns_UI3DSceneManager_SetCameraFOV {
// Gamebryo NiFrustum: the constructor NiFrustum(bool) 0x141bae200 zeroes the six planes and stores bOrtho at 0x18;
// NiCamera::SetViewFrustum 0x141bac520 reads left, right, top, bottom (0x00-0x0C), near (0x10) and far (0x14).
class NiFrustum
{
public:
    NiFrustum(bool bOrtho);

    float fLeft;    // 0x00
    float fRight;   // 0x04
    float fTop;     // 0x08
    float fBottom;  // 0x0C
    float fNear;    // 0x10
    float fFar;     // 0x14
    bool bOrtho;    // 0x18
};

// Gamebryo NiCamera: only the members from the frustum on. SetViewFrustum copies the frustum to 0x160 and raises
// its near plane to fFar / fMaxFarNearRatio (0x180) when that is larger: the largest far/near ratio the camera takes.
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);

    unsigned char unk00[0x160];    // NiAVObject and the rest of the camera state
    NiFrustum m_kFrustum;          // 0x160
    unsigned char unk17C[4];       // 0x17C
    float fMaxFarNearRatio;        // 0x180
};

// Gamebryo NiPointer<T>: a reference-counted pointer that converts to T*.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The 3D scene the interface renders into (288 bytes). Layout from the PDB up to the camera; the base
// (BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>) keeps its size as an unnamed field until its
// type is in include/.
class UI3DSceneManager
{
public:
    void SetCameraFOV(float afFOV);

    void* unk00;                                 // 0x00  BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>
    void* unk08;                                 // 0x08  BSCullingProcess* p3dInterfaceCullingProcess
    void* unk10;                                 // 0x10  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum
    NiPointer<NiCamera> spUICamera;              // 0x18
};

extern const float fUICameraNearDistance_uValue_str;    // 15.0: near plane of the interface camera
extern const float fUICameraFarDistance_uValue_str;    // 15000.0: far plane of the interface camera
extern unsigned int BSGraphics_gState_uiBackBufferWidth;   // the two values whose ratio scales top and bottom (height over width, as
extern unsigned int BSGraphics_gState_uiBackBufferHeight;   // uPipboyTargetHeight / uPipboyTargetWidth do in SetCameraFrustumForPipboy)
extern const float DEG_TO_RAD_UI3DSceneManager;    // 0.017453292 (DEG_TO_RAD)

// src: PC_PDB_2019 0x1412b6e90
void UI3DSceneManager::SetCameraFOV(float afFOV)
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        NiCamera* pCamera = spUICamera;   // read once: it stays in a register across the calls
        fr.fFar = fUICameraFarDistance_uValue_str;
        fr.fNear = fUICameraNearDistance_uValue_str;
        pCamera->fMaxFarNearRatio = fr.fFar / fr.fNear;
        const float fAspect = (float)BSGraphics_gState_uiBackBufferHeight / (float)BSGraphics_gState_uiBackBufferWidth;
        const float fTan = tanf(afFOV * DEG_TO_RAD_UI3DSceneManager * 0.15f);
        fr.bOrtho = false;
        fr.fLeft = -(fTan * 0.75f);
        fr.fRight = fTan * 0.75f;
        fr.fBottom = -(fTan * fAspect * 0.75f);
        fr.fTop = fTan * fAspect * 0.75f;
        pCamera->SetViewFrustum(fr);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraFOV

// @f4 0x1412b7070
namespace ns_UI3DSceneManager_SetCameraFrustumForPipboy {
// src: Gamebryo NiFrustum (PC_PDB_2019 constructor NiFrustum::NiFrustum 0x141bae200)
class NiFrustum
{
public:
    NiFrustum(bool bOrtho = false);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: Gamebryo NiCamera (only the members used here; SetViewFrustum 0x141bac520)
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);
    void SetMaxFarNearRatio(float fMaxFarNearRatio) { m_fMaxFarNearRatio = fMaxFarNearRatio; }

    unsigned char pad00[0x180];
    float m_fMaxFarNearRatio;   // 0x180
};

template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (UI3DSceneManager, 288 bytes; only the members used here)
class UI3DSceneManager
{
public:
    void SetCameraFrustumForPipboy();

    unsigned char pad00[0x18];
    NiPointer<NiCamera> spUICamera;   // 0x18
};

extern SettingT<INISettingCollection> fUICameraNearDistance;
extern SettingT<INISettingCollection> fUICameraFarDistance;
extern SettingT<INISettingCollection> fDefaultFOV;
extern SettingT<INIPrefSettingCollection> uPipboyTargetHeight;
extern SettingT<INIPrefSettingCollection> uPipboyTargetWidth;   // src: reasoned name uPipboyTargetWidth (not in the map)
extern float DEG_TO_RAD_UI3DSceneManager;   // src: reasoned (the scale the game applies to the FOV setting; meaning unknown)

// src: PC_PDB_2019 0x1412b7070
void UI3DSceneManager::SetCameraFrustumForPipboy()
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        fr.m_fFar = fUICameraFarDistance.uValue.f;   // Q14: far read before near (the game loads the far distance first)
        fr.m_fNear = fUICameraNearDistance.uValue.f;
        spUICamera->SetMaxFarNearRatio(fr.m_fFar / fr.m_fNear);
        const float fAspect = (float)uPipboyTargetHeight.uValue.u / (float)uPipboyTargetWidth.uValue.u;
        const float fTan = tanf(fDefaultFOV.uValue.f * DEG_TO_RAD_UI3DSceneManager * 0.15f);
        fr.m_bOrtho = false;
        fr.m_fLeft = -(fTan * 0.75f);
        fr.m_fRight = fTan * 0.75f;
        fr.m_fBottom = -(fTan * fAspect * 0.75f);
        fr.m_fTop = fTan * fAspect * 0.75f;
        spUICamera->SetViewFrustum(fr);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraFrustumForPipboy

// @f4 0x1412b7220
namespace ns_UI3DSceneManager_GetRayFromScreenPoint {
struct SceneCamera;
struct WorldPosition;
struct WorldDirection;

struct ScreenPoint
{
    float x;
    float y;
};

struct CameraView
{
    void* dispatch;
    void* owner;
    void* viewport;
    SceneCamera* camera;
};

extern uint32_t BSGraphics_gState_uiBackBufferWidth;
extern uint32_t BSGraphics_gState_uiBackBufferHeight;

bool NiCamera_WindowPointToRay(SceneCamera* camera, int32_t x, int32_t y, WorldDirection* direction,
                   WorldPosition* origin, float viewportWidth, float viewportHeight);

bool UI3DSceneManager_GetRayFromScreenPoint(CameraView* view, WorldPosition* origin, WorldDirection* direction, const ScreenPoint& point)
{
    return NiCamera_WindowPointToRay(view->camera, static_cast<int32_t>(point.x), static_cast<int32_t>(point.y),
                         direction, origin, static_cast<float>(BSGraphics_gState_uiBackBufferWidth), static_cast<float>(BSGraphics_gState_uiBackBufferHeight));
}
}   // namespace ns_UI3DSceneManager_GetRayFromScreenPoint

// @f4 0x1412b7280
namespace ns_UI3DSceneManager_GetScreenPointFromWorldPoint {
// The smoothing constant.  src: data in the executable
extern "C" float real_3727c5ac;

// Runs the interpolation with the two records and the constant.  src: traced callee
extern "C" void NiCamera_WorldPtToScreenPt3(void* pTarget, void* pSource, void* pRecord,
                              void* pField4, void* pField8, float fConstant);

// The three-word record.  src: reasoned name
struct Record {
    uint32_t m_uField0;   // +0x00
    uint32_t m_uField4;   // +0x04
    uint32_t m_uField8;   // +0x08
};

// The owner holding the target.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x18];
    void* m_pField18;   // +0x18
};

// Forwards the record to the interpolation routine.  src: reasoned name
void UI3DSceneManager_GetScreenPointFromWorldPoint(Owner* self, Record* pRecord, void* pSource)
{
    NiCamera_WorldPtToScreenPt3(self->m_pField18, pSource, pRecord,
                  (char*)pRecord + 4, (char*)pRecord + 8, real_3727c5ac);
}
}   // namespace ns_UI3DSceneManager_GetScreenPointFromWorldPoint

// @f4 0x1412b72c0
namespace ns_UI3DSceneManager_AddImageSpaceMod {
struct PointerArray
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    int Find(void* item) const
    {
        int index = -1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (index != -1)
                break;
            if (data[i] == item)
                index = i;
        }
        return index;
    }
};

struct Owner
{
    char pad000[0xa8];
    PointerArray items;   // 0xA8
};

void BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add(PointerArray* array, void** item);

// Appends the item to the owner's list unless it is null or already present.
void UI3DSceneManager_AddImageSpaceMod(Owner* owner, void** item)
{
    if (*item)
    {
        PointerArray* items = &owner->items;
        if (items->Find(*item) == -1)
            BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add(items, item);
    }
}
}   // namespace ns_UI3DSceneManager_AddImageSpaceMod

// @f4 0x1412b73c0
namespace ns_UI3DSceneManager_RefreshSchemeLights {
// Runs the sub-object's update.  src: reasoned name
extern "C" void MenuLight_ClearLights(void* aSub);

// Runs the shared update.  src: reasoned name
extern "C" void ShadowSceneNode_ProcessQueuedLights(void* a28, void* a8);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x08];
    void* m_p8;           // 0x08
    char pad010[0x18];
    void* m_p28;          // 0x28
    char pad030[0x40];
    void** m_p70;         // 0x70
    char pad078[0x10];
    unsigned int m_u88;   // 0x88
};

// Updates the active sub-object and runs the shared update.
// src: reasoned name
void UI3DSceneManager_RefreshSchemeLights(Self* self)
{
    unsigned int n = self->m_u88;
    if (n != 0)
    {
        void* sub = self->m_p70[n];
        if (sub != NULL)
            MenuLight_ClearLights(sub);
    }

    ShadowSceneNode_ProcessQueuedLights(self->m_p28, self->m_p8);
}
}   // namespace ns_UI3DSceneManager_RefreshSchemeLights

// @f4 0x1412b7400
namespace ns_UI3DSceneManager_InitLightingSchemes {
extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

extern "C" {
bool BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t growBy, uint32_t minCap, uint32_t elemSize);
}

class MenuLight;

class MenuLightArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Resize(uint32_t newSize)
    {
        if (size != newSize && capacity < newSize)
        {
            bool ok;
            if (capacity == 0)
            {
                ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(MenuLight*));
            }
            else
            {
                ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(MenuLight*));
            }
            if (!ok)
            {
                return;
            }
        }
        size = newSize;
    }

    MenuLight*& operator[](uint32_t idx)
    {
        return static_cast<MenuLight**>(data)[idx];
    }
};

class UI3DSceneManager
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pSchemeParentNodesA[8];
    MenuLightArray LightingSchemes;

protected:
    void InitLightingSchemes();
};

// src: PC_PDB_2019 0x1412b7400
void UI3DSceneManager::InitLightingSchemes()
{
    MemoryContextGuard guard;
    guard.Enter(0x42);

    LightingSchemes.Resize(8);
    for (uint32_t i = 0; i < 8; ++i)
    {
        LightingSchemes[i] = 0;
    }

    guard.Leave();
}
}   // namespace ns_UI3DSceneManager_InitLightingSchemes

// @f4 0x1412b7560
namespace ns_MenuLight_ClearLights {
struct Handle
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
    uint32_t unk0c;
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
    void* unkb8;
};

struct Manager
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(void* arg);
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Handle* unk20;
    Object* unk28;
    Manager* unk30;
    uint8_t unk38;
};

struct Global
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Manager* unk28;
};

extern Global* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;

void ShadowSceneNode_RemoveLight_NiPointer(Manager* manager, Handle** handle);

void MenuLight_ClearLights(Object* object)
{
    if (object->unk28)
        MenuLight_ClearLights(object->unk28);

    if (object->unk20)
    {
        Global* global = BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
        ShadowSceneNode_RemoveLight_NiPointer(global->unk28, &object->unk20);

        Manager* manager;
        if (object->unk38 && object->unk30)
            manager = object->unk30;
        else
            manager = BSTSingletonSDMBase_pinstanceS_UI3DSceneManager->unk28;

        manager->unk1e8(object->unk20->unkb8);

        (&object->unk30)[0] = 0;

        Handle* handle = object->unk20;
        if (handle)
        {
            object->unk20 = 0;
            long count0 = _InterlockedDecrement(&handle->refCount);
            if (count0 == 0)
                handle->unk08();
        }

        object->unk38 = 0;
    }
}
}   // namespace ns_MenuLight_ClearLights

// @f4 0x1412b7610
namespace ns_MenuLight_AttachLightsToNode {
// src: PC_PDB_2019 0x1412b7610

template <class T> struct NiPointer
{
    T* pObject;
};

struct NiColor
{
    float r, g, b;
};

class NiAVObject;
class NiNode;
class NiLight;

// NiAVObject's interface as the image lays out its vtable: the 58 slots a node inherits.
class NiAVObject
{
public:
    virtual void Destroy();                              // 0
    virtual void DeleteThis();                           // 1
    virtual const void* GetRTTI() const;                 // 2
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual int ReturnZero11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual int ReturnZero21();
    virtual void Unused22();
    virtual int ReturnZero23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void LoadBinary();                           // 27
    virtual void LinkObject();                           // 28
    virtual bool RegisterStreamables();                  // 29
    virtual void SaveBinary();                           // 30
    virtual bool IsEqual(NiAVObject* pObject);           // 31
    virtual void ProcessClone();                         // 32
    virtual void PostLinkObject();                       // 33
    virtual void Unused34();
    virtual const void* GetStreamableRTTI() const;       // 35
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void SetAppCulled(bool bCulled);             // 45
    virtual void Unused46();
    virtual void SetSelectiveUpdateFlags(bool& a, bool b, bool c);   // 47
    virtual void Unused48();
    virtual void UpdateSelectedDownwardPass();           // 49
    virtual void Unused50();
    virtual void Unused51();
    virtual void UpdateWorldData();                      // 52
    virtual void Unused53();
    virtual void UpdateTransforms();                     // 54
    virtual void Unused55();
    virtual void Unused56();
    virtual void OnVisible();                            // 57
};

// The node interface proper: the children operations follow NiAVObject's slots.
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* pkChild, bool bUseFirstFreeIndex);      // 58
    virtual void Unused59();
    virtual void DetachChild(NiAVObject* pkChild);                                // 60
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& spObject);   // 61
    virtual void DetachChildAt(unsigned int uiIndex, NiPointer<NiAVObject>& spObject);  // 62
    virtual void Unused63();
    virtual void SetAt(unsigned int uiIndex, NiAVObject* pkChild, NiPointer<NiAVObject>& spObject);  // 64
    virtual void Unused65();
    virtual void Unused66();

    uint8_t pad0[0x120];
    void* m_kChildren;        // 0x120
    uint8_t pad128[0x14];
    float fMeshLODFadeAmount; // 0x13c
};

class NiLight : public NiAVObject
{
};

class ShadowSceneNode : public NiNode
{
};

class NiCamera;
class BSShaderAccumulator;

struct UI3DSceneManager
{
    void* pUnused0;                                   // 0x00
    void* p3dInterfaceCullingProcess;                 // 0x08
    NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;  // 0x10
    NiPointer<NiCamera> spUICamera;                   // 0x18
    BSSpinLock ScenegraphLock;                        // 0x20
    ShadowSceneNode* pShadowNode;                     // 0x28
};

extern UI3DSceneManager* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;

struct BSLight
{
    void* pVtable;                    // 0x00
    volatile long uiRefCount;         // 0x08
    uint32_t uiPad0c;                 // 0x0c
    float fLODDimmer;                 // 0x10
    float fLuminance;                 // 0x14
    uint32_t usFrustumCull;           // 0x18
    uint32_t uiPad1c;                 // 0x1c
    float kGoboProjection[16];        // 0x20
    float kShapeRotation[9];          // 0x60
    uint32_t uiPad84[3];              // 0x84
    float bPointPosition[3];          // 0x90
    uint32_t uiPad9c;                 // 0x9c
    float fCenterAndHalfExtents[6];   // 0xa0
    NiPointer<NiLight> spLight;       // 0xb8
};

class MenuLight
{
public:
    NiColor Color;             // 0x00
    NiPoint3 Location;         // 0x0c
    float fRadius;             // 0x18
    float fDimmerValue;        // 0x1c
    NiPointer<BSLight> spLight;   // 0x20
    MenuLight* pNext;          // 0x28
    NiNode* pNode;             // 0x30
    bool bAttachedToNode;      // 0x38

    void AttachLightsToNode(NiNode* apNode);
};

void MenuLight::AttachLightsToNode(NiNode* apNode)
{
    if (pNext)
        pNext->AttachLightsToNode(apNode);

    if (spLight.pObject && apNode)
    {
        NiNode* pParent;
        if (bAttachedToNode && pNode)
            pParent = pNode;
        else
            pParent = BSTSingletonSDMBase_pinstanceS_UI3DSceneManager->pShadowNode;

        pParent->DetachChild(spLight.pObject->spLight.pObject);
        apNode->AttachChild(spLight.pObject->spLight.pObject, true);
        pNode = apNode;
        bAttachedToNode = true;
    }
}
}   // namespace ns_MenuLight_AttachLightsToNode

// @f4 0x1412b76a0
namespace ns_MenuLight_DeleteChildren {
// src: PC_PDB_2019 0x1412b76a0 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
void MenuLight_DeleteChildren(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void MenuLight_DeleteChildren(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    if ((*(uint64_t*)(self + 0x28) != (uint64_t)0)) {
        MenuLight_DeleteChildren((uint8_t*)*(uint64_t*)(self + 0x28));
    }
    t0 = *(uint64_t*)(self + 0x28);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20);
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t0, false);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)(self + 0x28) = (uint64_t)0;
}
}   // namespace ns_MenuLight_DeleteChildren

// @f4 0x1412b7720
namespace ns_MenuLight_SetLast {
struct Owner
{
    uint8_t unknown000[0x28];
    void* child;
};

void MenuLight_SetLast(Owner* object, void* child)
{
    void* previous = object->child;
    if (previous)
        MenuLight_SetLast((Owner*)previous, child);
    object->child = child;
}
}   // namespace ns_MenuLight_SetLast

// @f4 0x1412b77d0
namespace ns_Find_NiPointer_ImageSpaceModifierInstance_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NiPointer_ImageSpaceModifierInstance_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_ImageSpaceModifierInstance_ArrayEqualFunctor

// @f4 0x1412b7820
namespace ns_Find_NiPointer_ImageSpaceModifierInstance_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_ImageSpaceModifierInstance_BSTArray(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_ImageSpaceModifierInstance_BSTArray

// @f4 0x1412b7870
namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_MenuLight_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_MenuLight_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_ctor

// @f4 0x1412b7890
namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_ctor

// @f4 0x1412b78b0
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_ctor

// @f4 0x1412b7940
namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_dtor {
struct MenuLight;  // MenuLight
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_MenuLight_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MenuLightPtrArray::BSTArray_MenuLight_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_dtor

// @f4 0x1412b7980
namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor {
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
    void BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor() {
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
}   // namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor

// @f4 0x1412b79f0
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void INTERFACE_LIGHT_SCHEMEArray::BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor

// @f4 0x1412b7b10
namespace ns_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor {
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

void* NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor

// @f4 0x1412b7b80
namespace ns_MenuLight_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x20];
	NiRefObject* p20;
};


Object* MenuLight_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p20 = apThis->p20)
	{
		if (_InterlockedDecrement(&p20->m_uiRefCount) == 0)
			p20->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MenuLight_scalar_deleting_dtor

// @f4 0x1412b7d40
namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_Clear {
struct MenuLight;  // MenuLight

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MenuLightPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_Clear

// @f4 0x1412b7d70
namespace ns_BSTArray_Clear_ImageSpaceModifierInstance {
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
    void BSTArray_Clear_ImageSpaceModifierInstance(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_ImageSpaceModifierInstance(bool freeMem) {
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
}   // namespace ns_BSTArray_Clear_ImageSpaceModifierInstance

// @f4 0x1412b7df0
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Clear {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void INTERFACE_LIGHT_SCHEMEArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Clear

// @f4 0x1412b7e40
namespace ns_BSTArray_DestructItems_ImageSpaceModifierInstance {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_ImageSpaceModifierInstance(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_ImageSpaceModifierInstance

// @f4 0x1412b7ef0
namespace ns_BSTArray_MoveItems_ImageSpaceModifierInstance {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerImageSpaceModifierInstanceArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace ns_BSTArray_MoveItems_ImageSpaceModifierInstance

// @f4 0x1412b7f20
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_MoveItems {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void INTERFACE_LIGHT_SCHEMEArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412b7fa0
namespace ns_BSTArray_Remove_ImageSpaceModifierInstance {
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

class ImageSpaceModifierInstance : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x1412b7fa0
void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<ImageSpaceModifierInstance> Item;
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
}   // namespace ns_BSTArray_Remove_ImageSpaceModifierInstance

// @f4 0x1412b8080
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Remove {
void BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Remove

// @f4 0x1412b80e0
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_RemoveAt {
// Stand-in: its values are not used here.
enum INTERFACE_LIGHT_SCHEME {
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
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b80e0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<INTERFACE_LIGHT_SCHEME>);
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1412b8180
namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize {
struct PointerStorage
{
    void** entries;
    uint32_t capacity;
};

bool BSTArrayHeapAllocator_Allocate(PointerStorage* storage, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PointerStorage* storage, uint32_t capacity, uint32_t count,
                   uint32_t firstMovedEntry, uint32_t firstNewEntry, uint32_t entrySize);

struct PointerArray
{
    PointerStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
            count = 0;
    }

    bool BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize(uint32_t newCount);
};

bool PointerArray::BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize(uint32_t newCount)
{
    bool resized = true;
    if (newCount == 0)
    {
        Clear();
    }
    else if (newCount == count)
    {
        resized = newCount == count;
    }
    else if (newCount > storage.capacity)
    {
        resized = storage.capacity == 0
            ? BSTArrayHeapAllocator_Allocate(&storage, newCount, sizeof(void*))
            : BSTArrayHeapAllocator_Reallocate(&storage, newCount, count, 0, 0, sizeof(void*));
    }

    if (resized)
        count = newCount;
    return resized;
}
}   // namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize

// @f4 0x142acf9d0
namespace ns_init_UI3DSceneManager_fBookLightDimmerValue {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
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
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightDimmerValue;
void DestroyINISetting_fBookLightDimmerValue_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightDimmerValue:Interface"
void InitINISetting_fBookLightDimmerValue_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightDimmerValue, 1.75f);
    atexit_atonexit(DestroyINISetting_fBookLightDimmerValue_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightDimmerValue

// @f4 0x142acfa40
namespace ns_init_UI3DSceneManager_fBookLightRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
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
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightRadius;
void DestroyINISetting_fBookLightRadius_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightRadius:Interface"
void InitINISetting_fBookLightRadius_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightRadius, 400.0f);
    atexit_atonexit(DestroyINISetting_fBookLightRadius_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightRadius

// @f4 0x142acfab0
namespace ns_init_UI3DSceneManager_fBookLightX {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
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
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightX;
void DestroyINISetting_fBookLightX_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightX:Interface"
void InitINISetting_fBookLightX_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightX, 100.0f);
    atexit_atonexit(DestroyINISetting_fBookLightX_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightX

// @f4 0x142acfb20
namespace ns_init_UI3DSceneManager_fBookLightY {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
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
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightY;
void DestroyINISetting_fBookLightY_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightY:Interface"
void InitINISetting_fBookLightY_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightY, 350.0f);
    atexit_atonexit(DestroyINISetting_fBookLightY_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightY

// @f4 0x142acfb90
namespace ns_init_UI3DSceneManager_fBookLightZ {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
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
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightZ;
void DestroyINISetting_fBookLightZ_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightZ:Interface"
void InitINISetting_fBookLightZ_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightZ, 100.0f);
    atexit_atonexit(DestroyINISetting_fBookLightZ_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightZ

// @f4 0x142bf57c0
namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorB {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2DiffuseColorB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorB)
void DestroyINISetting_fBookLight2DiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorB);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorB

// @f4 0x142bf5800
namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorG {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2DiffuseColorG;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorG)
void DestroyINISetting_fBookLight2DiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorG = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorG);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorG

// @f4 0x142bf5840
namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorR {
extern "C" {
extern uint64_t UI3DSceneManager_fBookLight2DiffuseColorR;
extern void** SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* obj);
}

class INISettingCollection {};
template <class T> class SettingT {
public:
    virtual void Unk0() {}
};
template class SettingT<INISettingCollection>;

// atexit_UI3DSceneManager_fBookLight2DiffuseColorR: initialize the global INI setting object.
void atexit_UI3DSceneManager_fBookLight2DiffuseColorR()
{
    SettingT<INISettingCollection> obj;
    UI3DSceneManager_fBookLight2DiffuseColorR = *(uint64_t*)&obj;
    SettingT_INISettingCollection_InitCollection();
    void** reg = (void**)SettingT_INISettingCollection_pCollection;
    void** vt = (void**)reg[0];
    ((void(__fastcall*)(void*, void*))vt[2])(reg, &UI3DSceneManager_fBookLight2DiffuseColorR);
    Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorR);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorR

// @f4 0x142bf5880
namespace ns_atexit_UI3DSceneManager_fBookLight2DimmerValue {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2DimmerValue;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DimmerValue)
void DestroyINISetting_fBookLight2DimmerValue_Interface()
{
	UI3DSceneManager_fBookLight2DimmerValue = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLight2DimmerValue);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DimmerValue

// @f4 0x142bf58c0
namespace ns_atexit_UI3DSceneManager_fBookLight2Radius {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2Radius;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Radius:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Radius)
void DestroyINISetting_fBookLight2Radius_Interface()
{
	UI3DSceneManager_fBookLight2Radius = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Radius));
	Setting_dtor(&UI3DSceneManager_fBookLight2Radius);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2Radius

// @f4 0x142bf5900
namespace ns_atexit_UI3DSceneManager_fBookLight2X {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2X;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2X:Interface" (the key of the setting at UI3DSceneManager_fBookLight2X)
void DestroyINISetting_fBookLight2X_Interface()
{
	UI3DSceneManager_fBookLight2X = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2X));
	Setting_dtor(&UI3DSceneManager_fBookLight2X);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2X

// @f4 0x142bf5940
namespace ns_atexit_UI3DSceneManager_fBookLight2Y {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2Y;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Y:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Y)
void DestroyINISetting_fBookLight2Y_Interface()
{
	UI3DSceneManager_fBookLight2Y = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Y));
	Setting_dtor(&UI3DSceneManager_fBookLight2Y);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2Y

// @f4 0x142bf5980
namespace ns_atexit_UI3DSceneManager_fBookLight2Z {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2Z;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Z:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Z)
void DestroyINISetting_fBookLight2Z_Interface()
{
	UI3DSceneManager_fBookLight2Z = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Z));
	Setting_dtor(&UI3DSceneManager_fBookLight2Z);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2Z

// @f4 0x142bf59c0
namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorB {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorB)
void DestroyINISetting_fBookLightDiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorB);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorB

// @f4 0x142bf5a00
namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorG {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorG;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorG)
void DestroyINISetting_fBookLightDiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorG = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorG);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorG

// @f4 0x142bf5a40
namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorR {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorR;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorR:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorR)
void DestroyINISetting_fBookLightDiffuseColorR_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorR = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorR));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorR);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorR

// @f4 0x142bf5a80
namespace ns_atexit_UI3DSceneManager_fBookLightDimmerValue {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDimmerValue;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLightDimmerValue)
void DestroyINISetting_fBookLightDimmerValue_Interface()
{
	UI3DSceneManager_fBookLightDimmerValue = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLightDimmerValue);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDimmerValue

// @f4 0x142bf5ac0
namespace ns_atexit_UI3DSceneManager_fBookLightRadius {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightRadius;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightRadius:Interface" (the key of the setting at UI3DSceneManager_fBookLightRadius)
void DestroyINISetting_fBookLightRadius_Interface()
{
	UI3DSceneManager_fBookLightRadius = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightRadius));
	Setting_dtor(&UI3DSceneManager_fBookLightRadius);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightRadius

// @f4 0x142bf5b00
namespace ns_atexit_UI3DSceneManager_fBookLightX {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightX;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightX:Interface" (the key of the setting at UI3DSceneManager_fBookLightX)
void DestroyINISetting_fBookLightX_Interface()
{
	UI3DSceneManager_fBookLightX = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightX));
	Setting_dtor(&UI3DSceneManager_fBookLightX);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightX

// @f4 0x142bf5b40
namespace ns_atexit_UI3DSceneManager_fBookLightY {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightY;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightY:Interface" (the key of the setting at UI3DSceneManager_fBookLightY)
void DestroyINISetting_fBookLightY_Interface()
{
	UI3DSceneManager_fBookLightY = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightY));
	Setting_dtor(&UI3DSceneManager_fBookLightY);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightY

// @f4 0x142bf5b80
namespace ns_atexit_UI3DSceneManager_fBookLightZ {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightZ;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightZ:Interface" (the key of the setting at UI3DSceneManager_fBookLightZ)
void DestroyINISetting_fBookLightZ_Interface()
{
	UI3DSceneManager_fBookLightZ = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightZ));
	Setting_dtor(&UI3DSceneManager_fBookLightZ);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightZ
