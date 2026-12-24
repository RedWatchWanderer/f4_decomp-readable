// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>

// @f4 0x14124d000
#pragma push_macro("g_vectorfConstants")
namespace ns_PlayerCamera_UpdateCameraRigidBodyPos {
#define g_vectorfConstants g_vectorfConstants_2


extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // thread is inside a physics step

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdTag> {
  hknpBodyId() {}
  explicit hknpBodyId(int v) : hkHandle(v) {}
};
class hknpWorld : public hkReferencedObject {
public:
  char bodyManager[0x690 - sizeof(hkReferencedObject)];
  hknpThreadSafetyCheck check;
};
struct hknpActivationBehavior {
  enum Enum { ACTIVATE = 1 };
};
class hknpBSWorld : public hknpWorld {
public:
  void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                        hknpActivationBehavior::Enum activationBehavior) throw();
  void setBodyLinearVelocity(hknpBodyId bodyId,
                             const hkVector4f &linearVelocity) throw();
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self) throw();

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) throw() : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  WorldLock(hknpBSWorld *p) throw() : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = p;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class hknpShape : public hkReferencedObject {};
extern __m128 vBS2HkScaleSC_PlayerCamera, DirectX_g_XMMask3;
class TESObjectREFR;
class Actor;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = BSUntypedPointerHandle_21_5_hNull) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool valid() const { return this->value != BSUntypedPointerHandle_21_5_hNull; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();

  char formFields[0x12];
  unsigned char formType;
  char remainingForm[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  char actorData[0xd0 - sizeof(TESObjectREFR)];
  __m128 location;
};
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) throw() {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) throw() : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  ~MemoryContext() throw() { etMemContextS_2 = previous; }
};
class PlayerCamera {
public:
  char states[0x64];
  Handle hCameraTarget;
  char remainingStates[0x148 - 0x68];
  hknpBodyId CameraBodyId;
  hkRefPtr<hknpShape> spCameraShape;
  hkRefPtr<hknpBSWorld> spPhysicsWorld;
  void UpdateCameraRigidBodyPos() throw();
};

// src: PC_PDB_2019 0x14124d000
void PlayerCamera::UpdateCameraRigidBodyPos() throw() {
  NiPointer<Actor> sptarget;
  if (CameraBodyId.value() != 0x7fffffff &&
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          hCameraTarget, sptarget) &&
      sptarget.ptr && spPhysicsWorld.val()) {
    WorldLock lock(spPhysicsWorld.val());
    MemoryContext context(0x36);
    __m128 loc = sptarget.ptr->location;
    hkTransformf bodyTransf;
    bodyTransf.getRotation().setIdentity();
    hkVector4f position;
    position.m_quad = _mm_and_ps(_mm_mul_ps(loc, vBS2HkScaleSC_PlayerCamera), DirectX_g_XMMask3);
    bodyTransf.setTranslation(position);
    spPhysicsWorld.val()->setBodyTransform(CameraBodyId, bodyTransf,
                                           hknpActivationBehavior::ACTIVATE);
    spPhysicsWorld.val()->setBodyLinearVelocity(CameraBodyId,
                                                hkVector4f::getZero());
  }
}
}   // namespace ns_PlayerCamera_UpdateCameraRigidBodyPos
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14124d1b0
namespace ns_PlayerCamera_GetDefaultFOV {
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float PlayerCamera_GetDefaultFOV(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0xE0));
        if (value1 == value2) {
            float value4 = BSSceneGraph_fDefault1stPersonFOV_uValue_str;
            return value4;
        }
        float value3 = BSSceneGraph_fDefaultWorldFOV_uValue_str;
        return value3;
    }
    float value5 = BSSceneGraph_fDefaultWorldFOV_uValue_str;
    return value5;
}
}   // namespace ns_PlayerCamera_GetDefaultFOV

// @f4 0x14124d1e0
namespace ns_PlayerCamera_GetAdjustedWorldFOV {
extern "C" bool ShouldAdjust1stPersonFOVOnly(void* self);

extern "C" float PlayerCamera_GetAdjustedWorldFOV(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float result = *reinterpret_cast<float*>(p + 0x168);
    if (p[0x1A9] != 0) {
        result += *reinterpret_cast<float*>(p + 0x170);
        if (!ShouldAdjust1stPersonFOVOnly(self)) {
            result += *reinterpret_cast<float*>(p + 0x17C);
        }
    }
    return result;
}
}   // namespace ns_PlayerCamera_GetAdjustedWorldFOV

// @f4 0x14124d230
namespace ns_PlayerCamera_GetAdjusted1stPersonFOV {
// Only the members this function reads are declared here.
struct Subject {
    uint8_t pad0000[0x16c];
    float f016c;
    float f0170;
    uint8_t pad0174[0x17c - 0x174];
    float f017c;
    uint8_t pad0180[0x1a9 - 0x180];
    uint8_t f01a9;
};

float PlayerCamera_GetAdjusted1stPersonFOV(Subject* self)
{
    float result = self->f016c;
    if (self->f01a9 != 0) {
        result += self->f017c + self->f0170;
    }
    return result;
}
}   // namespace ns_PlayerCamera_GetAdjusted1stPersonFOV

// @f4 0x14124d260
namespace ns_PlayerCamera_ResetFOVToDefaults {
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PlayerCamera_ResetFOVToDefaults(char* p0)
{
    float v1 = BSSceneGraph_fDefault1stPersonFOV_uValue_str;
    *reinterpret_cast<float*>((p0 + 0x16C)) = v1;
    float v2 = BSSceneGraph_fDefaultWorldFOV_uValue_str;
    *reinterpret_cast<float*>((p0 + 0x168)) = v2;
}
}   // namespace ns_PlayerCamera_ResetFOVToDefaults

// @f4 0x14124d2e0
namespace ns_PlayerCamera_GetCameraTarget {
struct Object;

struct Object
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*);

void PlayerCamera_GetCameraTarget(Object* apArg1)
{
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&apArg1->m64);
}
}   // namespace ns_PlayerCamera_GetCameraTarget

// @f4 0x14124d2f0
namespace ns_PlayerCamera_SetCameraTarget {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* out);

extern "C" void PlayerCamera_SetCameraTarget(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x28) & 0x3FF) == 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = BSUntypedPointerHandle_21_5_hNull;
        return;
    }
    uint32_t value;
    BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&value);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = value;
}
}   // namespace ns_PlayerCamera_SetCameraTarget

// @f4 0x14124d340
namespace ns_PlayerCamera_CanActivateObjects {
class Actor
{
public:
    bool IsOnMount() const;
};
class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer_2;

class TESCameraState;
class PlayerCamera
{
public:
    bool CanActivateObjects() const;
private:
    enum CameraStates { kFirstPerson = 0, kThirdPerson = 8, kMount = 10 };
    bool QCameraEquals(unsigned int index) const
    {
        TESCameraState* current = *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
        TESCameraState* const* states = reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0xE0);
        return current && current == states[index];
    }
    bool IsEnabled() const { return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x30); }
};

// src: PC_PDB_2019 0x14124d340
bool PlayerCamera::CanActivateObjects() const
{
    return IsEnabled() && (QCameraEquals(kFirstPerson) || (QCameraEquals(kThirdPerson) && !pPlayer_2->IsOnMount()) || QCameraEquals(kMount));
}
}   // namespace ns_PlayerCamera_CanActivateObjects

// @f4 0x14124d3b0
namespace ns_PlayerCamera_UpdateTargetLooking {
// The handle-reference base of a reference: a vtable (DeleteThis at slot 1) and the handle/reference count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class Actor
{
public:
    static Actor* FromHandleRef(BSHandleRefObject* object)
    {
        return reinterpret_cast<Actor*>(reinterpret_cast<uint8_t*>(object) - 0x20);
    }

    void SetLooking(float pitch);  // SetLooking

    uint8_t formData[0x20];
    BSHandleRefObject handleRef;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// An owning reference pointer; the reference count lives in the handle-reference base.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                _InterlockedIncrement(&object->handleRef.refCount);
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->handleRef.DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// One slot of the global handle table: the age and in-use bits, and the object's handle-reference base.
struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    const uint32_t value = handle.handle;
    if (value == 0) {
        pointer = 0;
        return false;
    }

    const uint32_t index = value & 0x1fffff;
    const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    pointer = entry.object ? T::FromHandleRef(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (static_cast<uint32_t>(pointer.m_pObject->handleRef.refCount) >> 11) == index) {
        return true;
    }
    pointer = 0;
    return false;
}

struct TESCameraState
{
    uint8_t stateData[0x80];
    bool hasCameraNode;

    float FirstPersonState_GetCameraPitchFromNode() const;  // FirstPersonState::GetCameraPitchFromNode
};

struct VATS
{
    float GetPlayerUpdateMult() const;  // GetPlayerUpdateMult
};

struct InterfaceFlags
{
    uint8_t data[0xe01];
    uint8_t menuFlags;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_57;
extern InterfaceFlags* pPlayer_2;
extern float appTimer_fDelta;
extern float fPitchZeroBlendTime_G_uValue_str;

float hkbBlendCurveUtils_evaluateBlendCurve(int curveType, float t);                 // hkbBlendCurveUtils::evaluateBlendCurve

class PlayerCamera
{
public:
    void* vtable;
    uint8_t cameraData[0x20];
    TESCameraState* currentState;
    uint8_t baseData[0x64 - 0x30];
    BSPointerHandle<Actor> hCameraTarget;
    uint8_t tempReturnStates[0xe0 - 0x68];
    TESCameraState* cameraStates[13];
    uint8_t physicsData[0x198 - 0x148];
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;

    void UpdateTargetLooking();
};

// src: PC_PDB_2019 0x14124d3b0
// Points the camera target's head at the first-person pitch, or eases the pitch back to zero.
void PlayerCamera::UpdateTargetLooking()
{
    NiPointer<Actor> spcameraTarget;
    bool found = BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, spcameraTarget);
    Actor* target = spcameraTarget.m_pObject;
    if (found) {
        TESCameraState* firstPerson = cameraStates[0];
        if (currentState && currentState == firstPerson && firstPerson->hasCameraNode) {
            if (!(pPlayer_2->menuFlags & 0x20))
                target->SetLooking(firstPerson->FirstPersonState_GetCameraPitchFromNode());
        } else if (bZeroOutPitch) {
            const float pitchZeroRate = appTimer_fDelta;
            fTimeInPitchZero += pitchZeroRate * BSTSingletonSDMBase_pinstanceS_57->GetPlayerUpdateMult();
            float blend = 1.0f;
            if (fTimeInPitchZero >= fPitchZeroBlendTime_G_uValue_str) {
                bZeroOutPitch = false;
            } else {
                blend = hkbBlendCurveUtils_evaluateBlendCurve(0, fTimeInPitchZero / fPitchZeroBlendTime_G_uValue_str);
            }
            target->SetLooking((1.0f - blend) * fOriginalPitchToZero);
        }
    }
    if (target)
        target->handleRef.DecRefCount();
}
}   // namespace ns_PlayerCamera_UpdateTargetLooking

// @f4 0x14124d4f0
namespace ns_PlayerCamera_ProcessWeaponDrawnChange {
extern void* pPlayer_2;

bool Actor_IsOnMount(void* device);

struct Node;

struct Renderer {
    uint8_t unk00[0xe0];
    Node* slots[16];
};

struct Node {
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
    virtual void unk88(uint8_t enabled);
};

void PlayerCamera_ProcessWeaponDrawnChange(Renderer* renderer, uint8_t enabled)
{
    uint32_t index = Actor_IsOnMount(pPlayer_2) ? 10 : 8;
    Node* node = renderer->slots[index];
    if (node) {
        node->unk88(enabled);
    }
}
}   // namespace ns_PlayerCamera_ProcessWeaponDrawnChange

// @f4 0x14124d550
namespace ns_PlayerCamera_SetCameraOverride {
extern void* pPlayer_2;
extern void PlayerCharacter_SetBlendingOutFirstPersonRotationOffset(void* manager, unsigned char value);

// src: reasoned name; notifies the manager before updating a changed byte property.
void UpdateManagedByteProperty(void* owner, unsigned char value)
{
    void* property = *reinterpret_cast<void**>(static_cast<char*>(owner) + 0xe0);
    if (property) {
        unsigned char* currentValue =
            reinterpret_cast<unsigned char*>(static_cast<char*>(property) + 0x80);
        if (*currentValue != value) {
            PlayerCharacter_SetBlendingOutFirstPersonRotationOffset(pPlayer_2, value);
            *currentValue = value;
        }
    }
}
}   // namespace ns_PlayerCamera_SetCameraOverride

// @f4 0x14124d5a0
namespace ns_PlayerCamera_Set1stPersonCameraPitchOverride {
// The part's byte setting at +0x81.  src: reasoned name
struct Part {
    char unknown000[0x81];
    bool setting;
};

// An object with an optional part at +0xe0.  src: reasoned name
struct Owner {
    char unknown000[0xe0];
    Part* part;

    void PlayerCamera_Set1stPersonCameraPitchOverride(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::PlayerCamera_Set1stPersonCameraPitchOverride(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_PlayerCamera_Set1stPersonCameraPitchOverride

// @f4 0x14124d5c0
namespace ns_PlayerCamera_SetZeroOutPitch {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
    uint8_t pad65[0x133];
    int m198; // +0x198
    float m19c; // +0x19c
    uint8_t pad1a0[0x8];
    unsigned char m1a8; // +0x1a8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


unsigned char BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
float Actor_GetLooking(void*);

void PlayerCamera_SetZeroOutPitch(Object* apArg1, unsigned char apArg2)
{
    void* tmp;
    apArg1->m1a8 = apArg2;
    tmp = 0;
    if (apArg2 != 0)
    {
        unsigned char result = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&apArg1->m64, &tmp);
        Object2* value4 = (Object2*)tmp;
        if (result != 0)
        {
            void* value2 = tmp;
            float result2 = Actor_GetLooking(tmp);
            apArg1->m198 = 0;
            apArg1->m19c = result2;
            value4 = (Object2*)value2;
        }
        if (value4 != 0)
        {
            Object3* sub = (Object3*)&value4->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace ns_PlayerCamera_SetZeroOutPitch

// @f4 0x14124d650
namespace ns_PlayerCamera_RestoreCollidedActorFade {
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void Actor_FadeIn(void* self);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    uint8_t unk00[0x160];
    uint32_t unk160;
    uint8_t unk164[0x20];
    uint32_t unk184;
    uint8_t unk188[0x24];
    uint8_t unk1ac;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void PlayerCamera_RestoreCollidedActorFade(Cls* self)
{
    void* result = nullptr;
    bool ok = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&self->unk160, &result);
    void* ptr = result;
    if (ok) {
        if (self->unk1ac != 0) {
            Actor_FadeIn(ptr);
        }
        uint32_t v = BSUntypedPointerHandle_21_5_hNull;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk160 = v;
        self->unk184 = 0x3f800000U;
    }
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_PlayerCamera_RestoreCollidedActorFade
