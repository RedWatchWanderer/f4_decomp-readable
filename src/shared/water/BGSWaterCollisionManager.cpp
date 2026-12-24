// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <type_traits>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <emmintrin.h>

// @f4 0x1407d66c0
namespace ns_lambda_3917b636_operator_call_BGSWaterCollisionManager {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BGSWaterCollisionManager(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSWaterCollisionManager

// @f4 0x1407d6710
namespace ns_lambda_4b841932_operator_call_BGSWaterCollisionManager {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSWaterCollisionManager(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSWaterCollisionManager

// @f4 0x1407d6760
namespace ns_BGSWaterCollisionManager_PlaySplashEffects_float_NiPoint3 {
class NiMatrix3 {
public:
  __m128 axes[3];
};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
class BSSoundHandle {
public:
  unsigned iSoundID;
  unsigned char bAssumeSuccess, eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(0), eState(0) {}
};
class TESObjectCELL;
class NiAVObject;
class BSTempEffectParticle;
class TaskQueueInterface;
class TESWaterForm {
public:
  bool SuppressesSplashParticles() {
    typedef bool (*Predicate)(TESWaterForm *);
    return (*reinterpret_cast<Predicate **>(this))[32](this);
  }
};
struct PlayerCharacter {
  char actorData[0xb8];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
extern PlayerCharacter *pPlayer_2;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern const char *sSplashParticles_uValue_str;
extern const float fSplashSoundHeavy_uValue_str, fSplashSoundMedium_uValue_str, fSplashSoundLight_uValue_str, fSplashScale1_uValue_str,
    fSplashScale2_uValue_str, fSplashScale3_uValue_str, real_3f800000, real_3c23d70a;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
extern class BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition);
extern void BSAudioManager_GetSoundHandleByName(BSAudioManager *self, class BSSoundHandle &arHandle,
                          char const *apSoundName, float afDistance,
                          unsigned int auiUsageFlags, void *apData);
extern unsigned int BSSoundHandle_IsValid(BSSoundHandle const *self);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
extern class TESWaterForm *TESObjectCELL_GetWaterType(TESObjectCELL const *self);
extern float BSRandom_FloatTwoPi();
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern class BSTempEffectParticle *
BSTempEffectParticle_Spawn_BSTempEffectParticle_2(class TESObjectCELL *apCell, float afLifetime,
              char const *apParticleFilename, class NiMatrix3 const &aRotation,
              class NiPoint3 const &aPosition, float afScale,
              unsigned int auiFlags, class NiAVObject *apFollowObject);
extern void TaskQueueInterface_QueueAddRipple(TaskQueueInterface *self, float afSize,
                          class NiPoint3 const &aLocation);
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

namespace BGSWaterCollisionManager {
// src: PC_PDB_2019 0x1407d6760
void PlaySplashEffects(float afSplashingBodySize,
                       const NiPoint3 &arSplashLocation) {
  BSSoundHandle waterSound;
  float scale = real_3f800000;
  float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), arSplashLocation);
  if (afSplashingBodySize > fSplashSoundHeavy_uValue_str) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterLarge", distance, 17, 0);
    scale = fSplashScale1_uValue_str;
  } else if (afSplashingBodySize > fSplashSoundMedium_uValue_str) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterMedium", distance, 17,
                  0);
    scale = fSplashScale2_uValue_str;
  } else if (afSplashingBodySize > fSplashSoundLight_uValue_str) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterSmall", distance, 17, 0);
    scale = fSplashScale3_uValue_str;
  }

  if (static_cast<unsigned char>(BSSoundHandle_IsValid(&waterSound))) {
    BSSoundHandle_SetPosition(&waterSound, arSplashLocation);
    BSSoundHandle_Play(&waterSound);
  }
  if (scale > 0 && pPlayer_2->GetParentCell() &&
      TESObjectCELL_GetWaterType(pPlayer_2->GetParentCell()) &&
      !TESObjectCELL_GetWaterType(pPlayer_2->GetParentCell())
           ->SuppressesSplashParticles()) {
    RotationMatrix result = RotationMatrix::aroundZ(-BSRandom_FloatTwoPi());
    NiMatrix3 rotation;
    rotation.axes[0] = result.x;
    rotation.axes[1] = result.y;
    rotation.axes[2] = result.z;
    BSTempEffectParticle_Spawn_BSTempEffectParticle_2(pPlayer_2->GetParentCell(), real_3f800000, sSplashParticles_uValue_str,
                  rotation, arSplashLocation, scale, 1, 0);
  }
  TaskQueueInterface_QueueAddRipple(TaskQueueInterface_pInstance, real_3c23d70a, arSplashLocation);
}
} // namespace BGSWaterCollisionManager
}   // namespace ns_BGSWaterCollisionManager_PlaySplashEffects_float_NiPoint3

// @f4 0x1407d6c80
namespace ns_BGSWaterCollisionManager_SetAllEnabled {
class NodeBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

class Node : public NodeBase
{
public:
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x18];
    Node* next;
};

extern Node* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BGSWaterCollisionManager_SetAllEnabled(bool enable)
{
    Node* node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node)
    {
        if (!enable)
        {
            node->unknown00c |= 1;
            node->unknown028();
        }
        else
            node->unknown00c &= 0xfffffffe;
        node = node->next;
    }
}
}   // namespace ns_BGSWaterCollisionManager_SetAllEnabled

// @f4 0x1407d8500
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_ctor {
// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventHandlerInput;
struct hknpEvent;

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};

// src: PC_PDB_2019 0x141d7f7c0
struct hknpBodyId {
    hknpBodyId();

    unsigned int index; // src: reasoned name for the body identifier
};

// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};

hknpWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* collisionObject);
hknpWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collisionObject);

// src: reasoned intrusive reference count from the water update smart pointers
struct BSIntrusiveRefCounted {
protected:
    unsigned int refCount;
};

// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkPlaceableWater : public BGSWaterUpdateI {
public:
    bhkPlaceableWater(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && bhkNPCollisionObject_GetWorld(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        bhkNPCollisionObject_AccessWorld(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkPlaceableWater");
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_ctor

// @f4 0x1407d85b0
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_dtor {
namespace BGSWaterCollisionManager
{
class bhkPlaceableWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent();
void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(void* self);
void* bhkNPCollisionObject_GetWorld(void* p);
int* bhkNPCollisionObject_GetBodyId(void* p, int* out);
void* bhkNPCollisionObject_AccessWorld(void* p);
void* hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(void* z, int zero, int index);
void* hkSignal2_unsubscribe_BGSWaterCollisionManager_2(void* set, bool* found, void* key, WaterCallback cb);

void BGSWaterCollisionManager_bhkPlaceableWater_dtor(BGSWaterCollisionManager::bhkPlaceableWater* self)
{
    self->BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater();
    if (self->unk40 != 0)
    {
        if (bhkNPCollisionObject_GetWorld(self->unk40) != 0)
        {
            WaterCallback cb = { &BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            hkSignal2_unsubscribe_BGSWaterCollisionManager_2(
                hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(bhkNPCollisionObject_AccessWorld(p), 0, *bhkNPCollisionObject_GetBodyId(p, &out48)),
                &out40, self, cb);
        }
    }
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(self);
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_dtor

// @f4 0x1407d8660
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_GetWaterHeight {
// Returns the node that owns the water plane.  src: traced callee
extern "C" void* bhkNPCollisionObject_GetBody(void* pObject);

// The component mask for the water plane's third lane.  src: data in the
// executable (0, 0, -1, 0)
extern "C" __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager[4];

// The placeable water object.  src: RTTI
// (BGSWaterCollisionManager::bhkPlaceableWater)
struct bhkPlaceableWater {
    uint8_t m_pad00[0x40];
    void* m_pField40;   // +0x40
};

// Returns the masked plane vector with its third lane broadcast.
// src: RTTI (bhkPlaceableWater, virtual function slot 1)
//
// `_mm_load_ps` on the aligned mask forces the mask into xmm0 first and leaves
// the plane vector as the `andps` memory operand, which is the game's order.
__m128 BGSWaterCollisionManager_bhkPlaceableWater_GetWaterHeight(bhkPlaceableWater* self)
{
    void* pNode = bhkNPCollisionObject_GetBody(self->m_pField40);

    __m128 kMask = _mm_load_ps(hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager);
    __m128 kValue = _mm_and_ps(kMask, *(const __m128*)((char*)pNode + 0x30));

    __m128 kPairs = _mm_or_ps(kValue, _mm_shuffle_ps(kValue, kValue, 0x4e));
    return _mm_or_ps(kPairs, _mm_shuffle_ps(kPairs, kPairs, 0xb1));
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_GetWaterHeight

// @f4 0x1407d86a0
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_RefreshCameraInWater {
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_bhkPlaceableWater_RefreshCameraInWater() {}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_RefreshCameraInWater

// @f4 0x1407d86b0
namespace ns_BGSWaterCollisionManager_bhkWaterfall_ctor {
// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventHandlerInput;
struct hknpEvent;

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};

// src: PC_PDB_2019 0x141d7f7c0
struct hknpBodyId {
    hknpBodyId();

    unsigned int index; // src: reasoned name for the body identifier
};

// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};

hknpWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* collisionObject);
hknpWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collisionObject);

// src: reasoned intrusive reference count from the water update smart pointers
struct BSIntrusiveRefCounted {
protected:
    unsigned int refCount;
};

// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkWaterfall : public BGSWaterUpdateI {
public:
    bhkWaterfall(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkWaterfall::bhkWaterfall(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && bhkNPCollisionObject_GetWorld(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        bhkNPCollisionObject_AccessWorld(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkWaterfall");
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_ctor

// @f4 0x1407d8810
namespace ns_BGSWaterCollisionManager_bhkWaterfall_GetWaterHeight {
// Clears the vector result and returns zero.
float BGSWaterCollisionManager_bhkWaterfall_GetWaterHeight()
{
    return 0.0f;
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_GetWaterHeight

// @f4 0x1407d8820
namespace ns_BGSWaterCollisionManager_bhkWaterfall_Update {
class ActionArray;
struct hknpBodyId {
    uint32_t value;
};

// Reference-counted handle target; its vtable and count live in the subobject at +0x20.
class RefCountBase {
public:
    virtual void Release();
    virtual void DeleteThis();
    uint32_t refCount;  // +8
};

class TESObjectREFR {
public:
    void* vtable;              // +0
    uint64_t unk08;            // +8
    uint64_t unk10;            // +0x10
    uint64_t unk18;            // +0x18
    RefCountBase handleRef;    // +0x20
};

struct SmartPtr {
    TESObjectREFR* object;
};

class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI {
    public:
        virtual ~BGSWaterUpdateI();
        virtual void Update(float afDeltaTime) = 0;
        uint64_t unk08;
    };

    class bhkWaterfall : public BGSWaterUpdateI {
    public:
        virtual void Update(float afDeltaTime);  // src: PC_PDB_2019 0x1407d8820

        struct WaterBodyList {
            uint32_t capacityAndFlags;  // +0
            union {
                hknpBodyId inlineBody;
                hknpBodyId* bodyIds;
            };  // +8
            uint32_t bodyCount;  // +0x10
        };

        struct WaterUpdate {
            WaterBodyList bodies;  // +0
            uint32_t objectHandle; // +0x18
        };

        WaterUpdate** updates;      // +0x10
        uint64_t unk18;             // +0x18
        uint32_t updateCount;       // +0x20
        uint32_t unk24;             // +0x24
        uint64_t unk28;             // +0x28
        uint64_t unk30;             // +0x30
        const ActionArray* current; // +0x38
    };
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SmartPtr* out);
extern "C" void BGSWaterCollisionManager_ApplyCurrent(float delta, TESObjectREFR* target, hknpBodyId bodyId, const ActionArray& current);

void BGSWaterCollisionManager::bhkWaterfall::Update(float afDeltaTime) {
    uint32_t iSize = updateCount;
    if (iSize != 0) {
        int64_t remaining = iSize;
        uint64_t byteOffset = 0;
        do {
            WaterUpdate* update = *(WaterUpdate**)((char*)updates + byteOffset);
            const ActionArray* current = this->current;
            if (current != nullptr) {
                SmartPtr smart;
                smart.object = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&update->objectHandle, &smart);
                SmartPtr held = smart;
                if (held.object != nullptr) {
                    for (uint32_t bodyIndex = 0; bodyIndex < update->bodies.bodyCount; ++bodyIndex) {
                        const hknpBodyId* ids = (update->bodies.capacityAndFlags & 0x80000000u) != 0
                                                    ? &update->bodies.inlineBody
                                                    : update->bodies.bodyIds;
                        BGSWaterCollisionManager_ApplyCurrent(afDeltaTime, held.object, ids[bodyIndex], *current);
                    }

                    RefCountBase* ref = &held.object->handleRef;
                    if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3ff) == 0) {
                        ref->DeleteThis();
                    }
                }
            }
            byteOffset += 8;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_Update

// @f4 0x1407d8930
namespace ns_BGSWaterCollisionManager_bhkWaterfall_ResetAllWaterRefData {
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_bhkWaterfall_ResetAllWaterRefData() {}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_ResetAllWaterRefData

// @f4 0x1407d8940
namespace ns_BGSWaterCollisionManager_bhkWaterfall_GetIsSwimmable {
// Returns false.
bool BGSWaterCollisionManager_bhkWaterfall_GetIsSwimmable() { return false; }
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_GetIsSwimmable

// @f4 0x1407d8d80
namespace ns_BGSWaterCollisionManager_AutoWater_dtor {
namespace BGSWaterCollisionManager
{
class AutoWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent();
void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(void* self);
void* bhkNPCollisionObject_GetWorld(void* p);
int* bhkNPCollisionObject_GetBodyId(void* p, int* out);
void* bhkNPCollisionObject_AccessWorld(void* p);
void* hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(void* z, int zero, int index);
void* hkSignal2_unsubscribe_BGSWaterCollisionManager(void* set, bool* found, void* key, WaterCallback cb);

void BGSWaterCollisionManager_AutoWater_dtor(BGSWaterCollisionManager::AutoWater* self)
{
    self->BGSWaterCollisionManager::AutoWater::AutoWater();
    if (self->unk40 != 0)
    {
        if (bhkNPCollisionObject_GetWorld(self->unk40) != 0)
        {
            WaterCallback cb = { &BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            hkSignal2_unsubscribe_BGSWaterCollisionManager(
                hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(bhkNPCollisionObject_AccessWorld(p), 0, *bhkNPCollisionObject_GetBodyId(p, &out48)),
                &out40, self, cb);
        }
    }
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(self);
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_dtor

// @f4 0x1407d8e30
namespace ns_BGSWaterCollisionManager_AutoWater_GetWaterHeight {
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager[4];

struct MaskedState {
    uint64_t unk00;
    uint64_t unk08;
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
    __m128 mask;
};

__m128 BGSWaterCollisionManager_AutoWater_GetWaterHeight(const MaskedState* state)
{
    const __m128 constant = _mm_load_ps(hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager);
    __m128 result = _mm_and_ps(constant, state->mask);
    __m128 shifted = _mm_shuffle_ps(result, result, 0x4e);
    result = _mm_or_ps(shifted, result);
    shifted = _mm_shuffle_ps(result, result, 0xb1);
    result = _mm_or_ps(shifted, result);
    return result;
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_GetWaterHeight

// @f4 0x1407d8e60
namespace ns_BGSWaterCollisionManager_AutoWater_IsEnabled {
// src: reasoned name
struct Object {
    char unknown000[0xc];
    uint8_t flags;
    char unknown00d[0x33];
    void* data;

    bool BGSWaterCollisionManager_AutoWater_IsEnabled() const;
};

// True when flag 1 is clear and there is data.
bool Object::BGSWaterCollisionManager_AutoWater_IsEnabled() const
{
    return !(flags & 1) && data != 0;
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_IsEnabled

// @f4 0x1407d9320
namespace ns_BGSWaterCollisionManager_FindByHandle {
// src: REASONED compares the selected object field with the supplied field.
bool CompareDwordAt18WithArgumentField0E(const uint32_t* fields, const uint32_t* expected) {
    return fields[6] == expected[0];
}
}   // namespace ns_BGSWaterCollisionManager_FindByHandle

// @f4 0x1407d9330
namespace ns_BGSWaterCollisionManager_FindByBodyId {
struct hknpBodyId {
    uint32_t value;
};

struct BGSWaterCollisionManager {
    class RefInWater {
    public:
        struct BodyIdArray {
            uint32_t capacityAndFlags;
            uint32_t pad04;
            union {
                hknpBodyId* heapEntries;
                hknpBodyId localEntries[1];
            };
            uint32_t size;
        };

        BodyIdArray BodyIdA;
        uint32_t hRef;
        hknpBodyId CameraBodyId;
    };

    static bool FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x1407d9330
bool BGSWaterCollisionManager::FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId)
{
    int index = -1;
    for (uint32_t i = 0; i < apObject1->BodyIdA.size && index == -1; ++i) {
        hknpBodyId const* entries = (apObject1->BodyIdA.capacityAndFlags & 0x80000000)
            ? apObject1->BodyIdA.localEntries
            : apObject1->BodyIdA.heapEntries;
        if (entries[i].value == aBodyId.value)
            index = static_cast<int>(i);
    }
    return index != -1;
}
}   // namespace ns_BGSWaterCollisionManager_FindByBodyId

// @f4 0x1407d94c0
namespace ns_lambda_88d50a50_operator_call {
struct First;
struct Second;
struct Item;
void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(First* first, Item* item, Second* second);

// A callback's captured state.  src: reasoned name
struct Capture {
    First* first;
    Second** second;
};

// Hands each item to the captured state; always continues.
int lambda_88d50a50_operator_call(const Capture* capture, Item* item)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_Remove(capture->first, item, *capture->second);
    return 1;
}
}   // namespace ns_lambda_88d50a50_operator_call

// @f4 0x1407d9500
namespace ns_lambda_8863b402_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8863b402_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_8863b402_operator_call

// @f4 0x1407d9580
namespace ns_lambda_4cca1c7e_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4cca1c7e_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_4cca1c7e_operator_call

// @f4 0x1407d9610
namespace ns_lambda_f94e63a8_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f94e63a8_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_f94e63a8_operator_call

// @f4 0x1407d9660
namespace ns_lambda_f94e63a8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f94e63a8_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f94e63a8_helper_func_cdecl

// @f4 0x1407d96e0
namespace ns_lambda_32451c1f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_32451c1f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_32451c1f_operator_call

// @f4 0x1407d9700
namespace ns_lambda_32451c1f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_32451c1f_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_32451c1f_helper_func_cdecl

// @f4 0x1407d9830
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager

// @f4 0x1407d9920
namespace ns_Find_BGSWaterCollisionManager {
// Finds, from a start index on, the first element of an array that a test function accepts for a given value, and
// answers its index (-1 when there is none). Here: the water collision manager's references in water, tested
// against a physics body id.
// Names from the PDB (src: PDB 1.10.155): the Find template, QBuffer, BGSWaterCollisionManager::RefInWater, hknpBodyId and its
// handle value; the array is a private stand-in over include/ BSTArray.h until the BSTArray template arrives.

// src: PDB 1.10.155 (a Havok physics body handle)
struct hknpBodyId
{
    uint32_t m_value;
};

// src: PDB 1.10.155
class BGSWaterCollisionManager
{
public:
    class RefInWater;
};

// BSTArray<T, Allocator>: only what this function reads.
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Function, class Allocator, class Key>
uint32_t Find(const BSTArray<T, Allocator>& array, const Key& value, uint32_t startIndex, Function* test)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array.QSize();
    for (uint32_t i = startIndex; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (test(array[i], value))
            index = i;
    }
    return index;
}

template uint32_t Find<BGSWaterCollisionManager::RefInWater*,
                       bool(const BGSWaterCollisionManager::RefInWater*, hknpBodyId), BSTArrayHeapAllocator,
                       hknpBodyId>(const BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>& array,
                                   const hknpBodyId& value, uint32_t startIndex,
                                   bool (*test)(const BGSWaterCollisionManager::RefInWater*, hknpBodyId));
}   // namespace ns_Find_BGSWaterCollisionManager

// @f4 0x1407d99b0
namespace ns_Find_BGSWaterCollisionManager_2 {
template<class T> struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* items() const { return static_cast<T*>(data); }
};
uint32_t Find_BGSWaterCollisionManager(PointerArray<void*>* array, const uint32_t* key, uint32_t start,
    bool (*predicate)(void* item, uint32_t* key))
{
    uint32_t size = array->size;
    uint32_t result = 0xffffffff;
    for (uint32_t i = start; i < size && result == 0xffffffff; ++i)
    {
        uint32_t current = *key;
        if (predicate(array->items()[i], &current))
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BGSWaterCollisionManager_2

// @f4 0x1407d9a30
namespace ns_BSTArray_ForEach_lambda_7caa45bb {
struct Item;
struct Context;

uint32_t lambda_7caa45bb_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_7caa45bb(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_7caa45bb_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7caa45bb

// @f4 0x1407d9aa0
namespace ns_BSTSetBase_ForEach_lambda_88d50a50 {
extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(void* ctx, uint32_t key, void* extra);
struct _1407d9aa0_Ctx {
    void* p0;
    void** p8;
};
struct _1407d9aa0_Entry {
    uint32_t key;
    uint32_t pad04;
    _1407d9aa0_Entry* next;
};

struct _1407d9aa0_Iter {
    _1407d9aa0_Entry* cur;
    _1407d9aa0_Entry* end;

    _1407d9aa0_Iter(_1407d9aa0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1407d9aa0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1407d9aa0_Entry* entries;

    _1407d9aa0_Iter Begin() const {
        return _1407d9aa0_Iter(entries, cap);
    }

    _1407d9aa0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x1407d9aa0
void _1407d9aa0_TraverseEntries(_1407d9aa0_Table* table, _1407d9aa0_Ctx* ctx) {
    _1407d9aa0_Iter it = table->Begin();
    _1407d9aa0_Entry* end = table->End();
    while (it.cur != end) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Remove(ctx->p0, it.cur->key, *ctx->p8);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_88d50a50

// @f4 0x1407d9b40
namespace ns_BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The id of a physics body.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (32 bits)
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// The physics world.  src: RTTI
class hknpBSWorld;

// The water collision manager.  src: modding community (Buffout 4 PDB, name)
class BGSWaterCollisionManager {
public:
    // One update of the water collision.  src: modding community (Buffout 4 PDB, name)
    class BGSWaterUpdateI {
    public:
        // BGSWaterCollisionManager::BGSWaterUpdateI::Remove  // src: modding community (Buffout 4 PDB)
        void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(hknpBodyId body, hknpBSWorld* world);
    };
};

// A hash table: a set of physics body ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BodySet {
public:
    struct Entry {
        hknpBodyId key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatter  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_88d50a503d50315095209e347da75963_: removes each body from the update (its type has no name in C++).
struct RemoveBodies {
    void operator()(hknpBodyId body) const
    {
        update->BGSWaterCollisionManager_BGSWaterUpdateI_Remove(body, world);
    }

    BGSWaterCollisionManager::BGSWaterUpdateI* update;
    hknpBSWorld*& world;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BodySet::BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager<SetForEachConstShimFunctor<RemoveBodies>>(SetForEachConstShimFunctor<RemoveBodies>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager

// @f4 0x1407d9c40
namespace ns_hkSignal2_subscribe_BGSWaterCollisionManager {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_MemberSlot_vftable_3[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_BGSWaterCollisionManager(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_3);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_BGSWaterCollisionManager

// @f4 0x1407d9cd0
namespace ns_hkSignal2_subscribe_BGSWaterCollisionManager_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_MemberSlot_vftable[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_BGSWaterCollisionManager_2(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_BGSWaterCollisionManager_2

// @f4 0x1407d9d60
namespace ns_hkSignal2_subscribe_BGSWaterCollisionManager_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* Allocate(int32_t bytes);
};

struct MemoryRouter
{
    std::aligned_storage<0x58, 8>::type routerState;
    HavokAllocator* heap;
};

struct Waterfall;

struct MemberCallback
{
    uintptr_t method;
    int32_t thisAdjustment;
};

struct WaterfallSlot;
extern const void* const hkSlot_vftable[];

struct SlotLink
{
    const void* const* dispatch;
    WaterfallSlot* next;

    SlotLink(const uintptr_t& head) : dispatch(hkSlot_vftable)
    {
        next = reinterpret_cast<WaterfallSlot*>(head & ~uintptr_t(3));
    }
};

struct WaterfallSignal;

struct WaterfallSlot : SlotLink
{
    struct Receiver
    {
        Waterfall* target;
        explicit Receiver(Waterfall* waterfall) : target(waterfall) {}
    } receiver;
    MemberCallback callback;

    WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler);
};

struct WaterfallSignal
{
    uintptr_t taggedHead;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern const void* const hkSlot_vftable[];
extern const void* const hkSignal2_MemberSlot_vftable_2[];

inline WaterfallSlot::WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler)
    : SlotLink(signal->taggedHead), receiver(target)
{
    signal->taggedHead = (static_cast<uint32_t>(signal->taggedHead) & 3) |
                         reinterpret_cast<uintptr_t>(this);
    dispatch = hkSignal2_MemberSlot_vftable_2;
    _mm_storeu_ps(reinterpret_cast<float*>(&callback), handler);
}

WaterfallSlot* hkSignal2_subscribe_BGSWaterCollisionManager_3(WaterfallSignal* signal, Waterfall* receiver,
                            const MemberCallback& callback)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    WaterfallSlot* slot = static_cast<WaterfallSlot*>(router->heap->Allocate(sizeof(WaterfallSlot)));
    return slot ? new (slot) WaterfallSlot(signal, receiver,
        _mm_loadu_ps(reinterpret_cast<const float*>(&callback))) : 0;
}
}   // namespace ns_hkSignal2_subscribe_BGSWaterCollisionManager_3

// @f4 0x1407d9df0
namespace ns_hkSignal2_unsubscribe_BGSWaterCollisionManager {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_BGSWaterCollisionManager(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace ns_hkSignal2_unsubscribe_BGSWaterCollisionManager

// @f4 0x1407d9e10
namespace ns_hkSignal2_unsubscribe_BGSWaterCollisionManager_2 {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_BGSWaterCollisionManager_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace ns_hkSignal2_unsubscribe_BGSWaterCollisionManager_2

// @f4 0x1407d9e30
namespace ns_hkSignal2_unsubscribe_BGSWaterCollisionManager_3 {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_BGSWaterCollisionManager_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace ns_hkSignal2_unsubscribe_BGSWaterCollisionManager_3

// @f4 0x1407d9e50
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_ctor

// @f4 0x1407d9f90
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor_void {
extern char BSTScatterTableKernel_deadbeef_141;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);
void BSTArrayBase_ctor(BSTArrayBase* a);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

struct ObjectArray
{
    ObjectArray() throw() { BSTArrayHeapAllocator_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct RemoveSet
{
    RemoveSet() throw() : uiSize(0), uiFreeCount(0), uiFreeIdx(0), pEol(&BSTScatterTableKernel_deadbeef_141), pTable(0) {}
    char pad[12];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    void* pEol;
    void* pPad;
    void* pTable;
};

class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI;
    static BGSWaterUpdateI* spListHead;
};

class BGSWaterCollisionManager::BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI();
    virtual ~BGSWaterUpdateI();

    uint32_t uiFlags;                       // 0x0c
    ObjectArray ObjectA;                    // 0x10
    BGSWaterUpdateI* pNext;                 // 0x28
    void* pWaterType;                       // 0x30
    void* pCurrents;                        // 0x38
    void* spColObj;                         // 0x40
    RemoveSet RemovePostUpdate;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

// src: PC_PDB_2019 0x1407d9f90
BGSWaterCollisionManager::BGSWaterUpdateI::BGSWaterUpdateI()
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(0)
{
    BGSWaterUpdateI* head = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    BGSWaterUpdateI* p = head;
    bool found = false;
    while (p) {
        if (found)
            break;
        if (p == this)
            found = true;
        else
            p = p->pNext;
    }
    if (!found) {
        pNext = head;
        BGSWaterCollisionManager_BGSWaterUpdateI_pHead = this;
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor_void

// @f4 0x1407db0e0
namespace ns_BGSWaterCollisionManager_RefInWater_UpdateCurrents {
// addr: 0x1407db0e0
// src: reasoned, PC_PDB_2019 0x1407db0e0 RefInWater::UpdateCurrents

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct hknpBodyId
{
    uint32_t value;
};

struct ActionArray
{
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiEffectiveSize;
    uint32_t uiCount;
};

struct BSTSmallArray
{
    uint32_t uiAllocSize;
    union
    {
        hknpBodyId* pData;
        hknpBodyId Local[1];
    };
    uint32_t uiSize;

    hknpBodyId* GetData() throw()
    {
        return (uiAllocSize & 0x80000000) ? Local : pData;
    }
};

struct RefInWater_1407db0e0
{
    void BGSWaterCollisionManager_RefInWater_UpdateCurrents(float afDeltaTime, const ActionArray* apCurrents);

    BSTSmallArray BodyIdA;
    uint32_t hRef;
    hknpBodyId CameraBodyId;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out) throw();
void BGSWaterCollisionManager_ApplyCurrent(float afDeltaTime, TESObjectREFR* apRef, hknpBodyId aBodyId, const ActionArray& apCurrents) throw();

struct RefHolder
{
    TESObjectREFR* m_pObject;
    RefHolder(TESObjectREFR* p) throw() : m_pObject(p) {}
    ~RefHolder() throw() { m_pObject->DecRefCount(); }
};

void RefInWater_1407db0e0::BGSWaterCollisionManager_RefInWater_UpdateCurrents(float afDeltaTime, const ActionArray* apCurrents)
{
    if (apCurrents)
    {
        TESObjectREFR* spref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&hRef, &spref);
        if (spref)
        {
            RefHolder ref(spref);
            for (uint32_t i = 0; i < BodyIdA.uiSize; ++i)
                BGSWaterCollisionManager_ApplyCurrent(afDeltaTime, ref.m_pObject, BodyIdA.GetData()[i], *apCurrents);
        }
    }
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_UpdateCurrents

// @f4 0x1407db1a0
namespace ns_hknpWorld_accessMotionPropertiesLibrary {
// The first sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void* sub);

// The second sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* sub);

// The third sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* sub);

// The fourth sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(void* sub);

// The sub-object reset four times in turn.  src: reasoned name
struct Sub
{
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
struct Self
{
    uint8_t m_pad000[0x5d0];
    void* m_pField5d0;   // +0x5d0
    uint8_t m_pad5d8[0xb8];
    Sub m_sub690;        // +0x690
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle
{
    Sub* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* hknpWorld_accessMotionPropertiesLibrary(Self* self)
{
    SubHandle handle;
    handle.m_pSub = &self->m_sub690;

    hknpThreadSafetyCheck_acquireWriteAccess(handle.m_pSub);
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);

    void* r = self->m_pField5d0;

    hknpThreadSafetyCheck_releaseWriteAccess(handle.m_pSub);
    return r;
}
}   // namespace ns_hknpWorld_accessMotionPropertiesLibrary

// @f4 0x1407db210
namespace ns_hkSignal2_MemberSlot_call_BGSWaterCollisionManager {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_BGSWaterCollisionManager(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_BGSWaterCollisionManager

// @f4 0x1407db220
namespace ns_hkSignal2_MemberSlot_call_BGSWaterCollisionManager_2 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_BGSWaterCollisionManager_2(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_BGSWaterCollisionManager_2

// @f4 0x1407db230
namespace ns_hkSignal2_MemberSlot_call_BGSWaterCollisionManager_3 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_BGSWaterCollisionManager_3(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_BGSWaterCollisionManager_3

// @f4 0x1407db240
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_end

// @f4 0x1407db270
namespace ns_hknpMotionPropertiesLibrary_getEntry {
struct hknpMotionPropertiesLibrary_getEntry_Entry
{
    uint8_t data[0x40];
};

// Reasoned: the entry at a 16-bit index (entries at 0x28).
struct hknpMotionPropertiesLibrary_getEntry_Table
{
    hknpMotionPropertiesLibrary_getEntry_Entry* hknpMotionPropertiesLibrary_getEntry(uint16_t index);

    uint8_t              unk00[0x28];
    hknpMotionPropertiesLibrary_getEntry_Entry* entries; // 0x28
};

hknpMotionPropertiesLibrary_getEntry_Entry* hknpMotionPropertiesLibrary_getEntry_Table::hknpMotionPropertiesLibrary_getEntry(uint16_t index)
{
    return &entries[index];
}
}   // namespace ns_hknpMotionPropertiesLibrary_getEntry

// @f4 0x1407db280
namespace ns_hknpWorld_getGravity {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* self);

extern "C" void* hknpWorld_getGravity(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    hknpThreadSafetyCheck_acquireReadAccess(p + 0x690);
    hknpThreadSafetyCheck_releaseReadAccess(p + 0x690);
    return p + 0x5B0;
}
}   // namespace ns_hknpWorld_getGravity

// @f4 0x1407db2c0
namespace ns_hknpWorld_getMotionPropertiesLibrary {
struct Lock_1407db2c0
{
    void hknpThreadSafetyCheck_acquireReadAccess() throw();     // Lock
    void hknpThreadSafetyCheck_releaseReadAccess() throw();     // Unlock
};

struct AutoLock
{
    explicit AutoLock(Lock_1407db2c0* l) throw() : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~AutoLock() throw() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }

    Lock_1407db2c0* lock;
};

struct Owner
{
    char pad00[0x5d0];
    void* value;                      // 0x5d0
    char pad5d8[0x690 - 0x5d8];
    Lock_1407db2c0 lock;              // 0x690

    void* hknpWorld_getMotionPropertiesLibrary();
};

void* Owner::hknpWorld_getMotionPropertiesLibrary()
{
    AutoLock guard(&lock);
    return value;
}
}   // namespace ns_hknpWorld_getMotionPropertiesLibrary

// @f4 0x1407db330
namespace ns_hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager {
struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager(hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self* self, hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager

// @f4 0x1407db370
namespace ns_hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager_2 {
struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager_2(hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self* self, hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager_2

// @f4 0x1407db3b0
namespace ns_hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager_3 {
struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager_3(hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Self* self, hkSignal2_MemberSlot_matchMethod_TESObjectCELL_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_BGSWaterCollisionManager_3

// @f4 0x1407db3f0
namespace ns_hkVector4f_mul4 {
// A four-component float vector stored as one SSE register.
struct Vec4f
{
    __m128 m;
    void hkVector4f_mul4(const Vec4f* factor);
};

// Component-wise multiply of this vector by another, in place.
void Vec4f::hkVector4f_mul4(const Vec4f* factor)
{
    m = _mm_mul_ps(factor->m, m);
}
}   // namespace ns_hkVector4f_mul4

// @f4 0x1407db400
namespace ns_hkVector4f_setSub4 {
// src: Havok hkVector4
struct hkVector4_1407db400
{
    void hkVector4f_setSub4(const hkVector4_1407db400& a, const hkVector4_1407db400& b); // setSub
    __m128 quad;
};

void hkVector4_1407db400::hkVector4f_setSub4(const hkVector4_1407db400& a, const hkVector4_1407db400& b)
{
    quad = _mm_sub_ps(a.quad, b.quad);
}
}   // namespace ns_hkVector4f_setSub4

// @f4 0x1407db410
namespace ns_hkVector4f_setW {
// hkVector4f_setW: recombine the four-float vector at [rcx], taking the high
// pair of the unpack of [rcx] with [rdx] and the low pair of [rcx] itself.
// src: reasoned name (SSE shuffle/unpack sequence on a four-float vector)
void hkVector4f_setW(float* dst, const float* src)
{
    __m128 a = _mm_load_ps(dst);
    __m128 hi = _mm_unpackhi_ps(a, _mm_load_ps(src));
    __m128 result = _mm_shuffle_ps(a, hi, 0xC4);
    _mm_store_ps(dst, result);
}
}   // namespace ns_hkVector4f_setW

// @f4 0x1407db430
namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_val {
// Holds the pointer this accessor returns.
struct Holder
{
    void* value; // 00
};

// Returns the held pointer.
void* hkRefPtr_hknpMotionPropertiesLibrary_val(Holder* self)
{
    return self->value;
}
}   // namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_val

// @f4 0x1407db440
namespace ns_hkHandle_value_BGSWaterCollisionManager {
// Holds the word this accessor returns.
struct Holder
{
    uint16_t value; // 00
};

// Returns the held word.
uint16_t hkHandle_value_BGSWaterCollisionManager(Holder* self)
{
    return self->value;
}
}   // namespace ns_hkHandle_value_BGSWaterCollisionManager
