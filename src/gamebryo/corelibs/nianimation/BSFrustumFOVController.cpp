// Functions of gamebryo/corelibs/nianimation/BSFrustumFOVController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c4a720
namespace ns_BSFrustumFOVController_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSFrustumFOVController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c4a720_Tls {
    uint32_t prev;
    _141c4a720_Tls(uint32_t v) : prev(etMemContextS_2) {
        etMemContextS_2 = v;
    }
    ~_141c4a720_Tls() {
        etMemContextS_2 = prev;
    }
};

struct _141c4a720_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    _141c4a720_Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _141c4a720_Obj* obj = (_141c4a720_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSFrustumFOVController_vftable;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_BSFrustumFOVController_CreateClone

// @f4 0x141c4a800
namespace ns_BSFrustumFOVController_LoadBinary {
// src: PC_PDB_2019 0x141c4a800
class NiStream;

class NiFloatInterpController
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class BSFrustumFOVController : public NiFloatInterpController
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern "C" bool NiFloatInterpController_LoadBinary(NiFloatInterpController* controller, NiStream& kStream);

// src: PC_PDB_2019 0x141c4a800
bool BSFrustumFOVController::RegisterStreamables(NiStream& kStream)
{
    return NiFloatInterpController_LoadBinary(this, kStream);
}
}   // namespace ns_BSFrustumFOVController_LoadBinary

// @f4 0x141c4a810
namespace ns_BSFrustumFOVController_LinkObject {
void NiFloatInterpController_LinkObject();

void BSFrustumFOVController_LinkObject(void)
{
    NiFloatInterpController_LinkObject();
    return;
}
}   // namespace ns_BSFrustumFOVController_LinkObject

// @f4 0x141c4a820
namespace ns_BSFrustumFOVController_RegisterStreamables {
void NiFloatInterpController_RegisterStreamables();

void BSFrustumFOVController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace ns_BSFrustumFOVController_RegisterStreamables

// @f4 0x141c4a830
namespace ns_BSFrustumFOVController_SaveBinary {
void NiFloatInterpController_SaveBinary();

void BSFrustumFOVController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}
}   // namespace ns_BSFrustumFOVController_SaveBinary

// @f4 0x141c4a840
namespace ns_BSFrustumFOVController_IsEqual {
void NiFloatInterpController_IsEqual();

void BSFrustumFOVController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}
}   // namespace ns_BSFrustumFOVController_IsEqual

// @f4 0x141c4a850
namespace ns_BSFrustumFOVController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* BSFrustumFOVController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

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

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a BSFrustumFOVController instance under TLS tag 0x74.
// src: reasoned name
void* Create_BSFrustumFOVController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSFrustumFOVController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_BSFrustumFOVController_CreateObject

// @f4 0x141c4a900
namespace ns_BSFrustumFOVController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSFrustumFOVController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSFrustumFOVController_ctor();
};
// Base class constructor.
void NiFloatInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSFrustumFOVController_ctor()
{
    NiFloatInterpController_ctor(this);
    vftable = BSFrustumFOVController_vftable;
    return this;
}
}   // namespace ns_BSFrustumFOVController_ctor

// @f4 0x141c4a930
namespace ns_BSFrustumFOVController_Update {
extern const float NiInterpController_INVALID_TIME;

class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};
class NiCamera {
public:
    char sceneObjectAndWorldToCam[0x160];
    NiFrustum m_kViewFrustum;
};
class NiInterpolator;
struct InterpolatorMethods {
    void* objectAndInterpolation[44];
    bool (*UpdateFloat)(NiInterpolator*, float, NiCamera*, float&);
    void* channelOperations[12];
    bool (*AlwaysUpdate)(NiInterpolator*);
};
class NiInterpolator {
public:
    InterpolatorMethods* methods;
};
class NiTimeController {
public:
    virtual ~NiTimeController();
    unsigned refCount, objectFlags;
    unsigned short m_uFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiCamera* m_pkTarget;
    NiTimeController* m_spNext;
};
class NiUpdateData { public: float fTime; };
class BSFrustumFOVController : public NiTimeController {
    NiInterpolator* m_spInterpolator;
public:
    virtual void Update(NiUpdateData& UpdateData);
};
extern bool NiTimeController_DontDoUpdate(NiTimeController *self, float fTime);
extern void NiCamera_SetViewFrustum(NiCamera *self, NiFrustum const& kFrustum);

// src: PC_PDB_2019 0x141c4a930
void BSFrustumFOVController::Update(NiUpdateData& UpdateData)
{
    if (static_cast<unsigned char>(m_uFlags >> 5) & 1)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (NiTimeController_DontDoUpdate(this, UpdateData.fTime) &&
             (!m_spInterpolator || !m_spInterpolator->methods->AlwaysUpdate(m_spInterpolator)))
        return;

    float ftanFOV;
    if (m_spInterpolator && m_spInterpolator->methods->UpdateFloat(
            m_spInterpolator, m_fScaledTime, m_pkTarget, ftanFOV)) {
        NiCamera* camera = m_pkTarget;
        NiFrustum newFrustum = camera->m_kViewFrustum;
        newFrustum.m_fLeft = -ftanFOV;
        newFrustum.m_fRight = ftanFOV;
        newFrustum.m_fTop = ftanFOV * 0.75f;
        newFrustum.m_fBottom = ftanFOV * -0.75f;
        NiCamera_SetViewFrustum(camera, newFrustum);
    }
}
}   // namespace ns_BSFrustumFOVController_Update

// @f4 0x141c4aa70
namespace ns_BSFrustumFOVController_InterpTargetIsCorrectType {
// addr: 0x141c4aa70
// src: reasoned from disassembly - RTTI base-class chain membership test

struct Rtti {
    void* name;
    Rtti* base;
};

struct Obj {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual Rtti* rtti() = 0;
};

extern Rtti NiCamera_ms_RTTI;

bool BSFrustumFOVController_InterpTargetIsCorrectType(void* a1, Obj* obj)
{
    if (!obj)
        return false;
    Rtti* t = obj->rtti();
    while (t) {
        if (t == &NiCamera_ms_RTTI)
            return true;
        t = t->base;
    }
    return false;
}
}   // namespace ns_BSFrustumFOVController_InterpTargetIsCorrectType

// @f4 0x141c4aac0
namespace ns_BSFrustumFOVController_GetTargetFloatValue {
// The camera object holding the field of view.  src: reasoned name
struct Camera {
    uint8_t m_pad000[0x164];
    float m_fField164;   // +0x164
};

// The controller that owns the camera.  src: RTTI (BSFrustumFOVController)
struct BSFrustumFOVController {
    uint8_t m_pad00[0x38];
    Camera* m_pField38;  // +0x38
};

// The angle scale.  src: data in the executable
extern "C" float real_40000000;

// Writes the controller's vertical half-angle.  src: RTTI (BSFrustumFOVController,
// virtual function slot 64)
void BSFrustumFOVController_GetTargetFloatValue(BSFrustumFOVController* self, float* pResult)
{
    Camera* pCamera = self->m_pField38;
    *pResult = atanf(pCamera->m_fField164) * real_40000000;
}
}   // namespace ns_BSFrustumFOVController_GetTargetFloatValue

// @f4 0x141c4ab00
namespace ns_CreateNS_BSFrustumFOVController_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSFrustumFOVController_CreateObject();

void CreateNS_BSFrustumFOVController_Create(void)
{
    BSFrustumFOVController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSFrustumFOVController_Create

// @f4 0x141c4ab10
namespace ns_BSFrustumFOVController_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiTimeController_dtor(void* apThis);

void BSFrustumFOVController_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace ns_BSFrustumFOVController_dtor

// @f4 0x141c4ab40
namespace ns_BSFrustumFOVController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class BSFrustumFOVControllerMemberRef {
public:
    virtual ~BSFrustumFOVControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVBSFrustumFOVController@@); the reference it holds at +0x48
struct BSFrustumFOVControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    BSFrustumFOVControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of BSFrustumFOVController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSFrustumFOVControllerDtorView* object, unsigned int flags)
{
    BSFrustumFOVControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSFrustumFOVController_scalar_deleting_dtor

// @f4 0x141c4abb0
namespace ns_BSFrustumFOVController_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSFrustumFOVController_ms_RTTI;

class BSFrustumFOVController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFrustumFOVController::GetRTTI() const
{
    return &BSFrustumFOVController_ms_RTTI;
}
}   // namespace ns_BSFrustumFOVController_GetRTTI

// @f4 0x142af1eb0
namespace ns_init_BSFrustumFOVController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFrustumFOVController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFrustumFOVController type by name.  src: STRING "BSFrustumFOVController"
void init_BSFrustumFOVController_ms_RTTI()
{
    NiRTTI_ctor(&BSFrustumFOVController_ms_RTTI, "BSFrustumFOVController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace ns_init_BSFrustumFOVController_ms_RTTI
