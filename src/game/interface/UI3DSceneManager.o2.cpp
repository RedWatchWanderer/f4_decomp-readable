// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include <math.h>
#include "Setting.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1412b5fd0
namespace ns_UI3DSceneManager_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* ptr, uint8_t val);

class UI3DSceneManager;
extern UI3DSceneManager* BSTSingletonSDMBase_pinstanceS_291;

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct Sub100 {
    uint8_t data[0x20];
    Sub100() {
        InitializeFieldsFromArgumentAt18And0And8And10(data, 0);
    }
};

struct SingletonBase {
    SingletonBase() {
        BSTSingletonSDMBase_pinstanceS_291 = reinterpret_cast<UI3DSceneManager*>(this);
    }
    uint64_t pad00;
    uint64_t pad08;
};

class UI3DSceneManager : public SingletonBase {
public:
    UI3DSceneManager();
    uint64_t unk10;
    uint64_t unk18;
    SpinLockInit lock20;
    uint64_t pad28;
    uint64_t arr30[8];
    ArrWrap arr70;
    uint64_t pad88;
    ArrWrap arr90;
    ArrWrap arrA8;
    uint8_t padC0[0x40];
    Sub100 sub100;

protected:
    void InitLightingSchemes();
};

UI3DSceneManager::UI3DSceneManager()
    : SingletonBase()
    , unk10(0)
    , unk18(0)
    , lock20()
    , arr70()
    , arr90()
    , arrA8()
    , sub100()
{
    std::memset(arr30, 0, sizeof(arr30));
    InitLightingSchemes();
}
}   // namespace ns_UI3DSceneManager_ctor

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
extern SettingT<INIPrefSettingCollection> uPipboyTargetWidth_2;   // src: reasoned name uPipboyTargetWidth (not in the map)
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
        const float fAspect = (float)uPipboyTargetHeight.uValue.u / (float)uPipboyTargetWidth_2.uValue.u;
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
extern "C" void NiCamera_WorldPtToScreenPt3_NiPoint3_float_float_float_float(void* pTarget, void* pSource, void* pRecord,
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
    NiCamera_WorldPtToScreenPt3_NiPoint3_float_float_float_float(self->m_pField18, pSource, pRecord,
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
extern __declspec(thread) int32_t etMemContextS_2;

struct MemoryContextGuard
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

extern Global* BSTSingletonSDMBase_pinstanceS_291;

void ShadowSceneNode_RemoveLight_NiPointer_BSLight(Manager* manager, Handle** handle);

void MenuLight_ClearLights(Object* object)
{
    if (object->unk28)
        MenuLight_ClearLights(object->unk28);

    if (object->unk20)
    {
        Global* global = BSTSingletonSDMBase_pinstanceS_291;
        ShadowSceneNode_RemoveLight_NiPointer_BSLight(global->unk28, &object->unk20);

        Manager* manager;
        if (object->unk38 && object->unk30)
            manager = object->unk30;
        else
            manager = BSTSingletonSDMBase_pinstanceS_291->unk28;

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

extern UI3DSceneManager* BSTSingletonSDMBase_pinstanceS_291;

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
            pParent = BSTSingletonSDMBase_pinstanceS_291->pShadowNode;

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
namespace ns_Find_UI3DSceneManager {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_UI3DSceneManager(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_UI3DSceneManager

// @f4 0x1412b7820
namespace ns_Find_UI3DSceneManager_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_UI3DSceneManager_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_UI3DSceneManager_2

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

// @f4 0x1412b7bf0
namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class ImageSpaceModifierInstance : public NiRefObject {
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

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<ImageSpaceModifierInstance>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t ImageSpaceModifierInstanceNiPtrArray::Add(const NiPointer<ImageSpaceModifierInstance>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<ImageSpaceModifierInstance>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<ImageSpaceModifierInstance>*>(data)[index]) NiPointer<ImageSpaceModifierInstance>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add

// @f4 0x1412b7c60
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Add {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Add

// @f4 0x1412b7cc0
namespace ns_BSTArray_AddUninitialized_UI3DSceneManager {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerImageSpaceModifierInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_UI3DSceneManager

// @f4 0x1412b7d00
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_AddUninitialized {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t INTERFACE_LIGHT_SCHEMEArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_AddUninitialized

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
namespace ns_BSTArray_Clear_UI3DSceneManager {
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
    void BSTArray_Clear_UI3DSceneManager(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_UI3DSceneManager(bool freeMem) {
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
}   // namespace ns_BSTArray_Clear_UI3DSceneManager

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
namespace ns_BSTArray_DestructItems_UI3DSceneManager {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_UI3DSceneManager(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_UI3DSceneManager

// @f4 0x1412b7ef0
namespace ns_BSTArray_MoveItems_UI3DSceneManager {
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
}   // namespace ns_BSTArray_MoveItems_UI3DSceneManager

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
namespace ns_BSTArray_Remove_UI3DSceneManager {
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
}   // namespace ns_BSTArray_Remove_UI3DSceneManager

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
