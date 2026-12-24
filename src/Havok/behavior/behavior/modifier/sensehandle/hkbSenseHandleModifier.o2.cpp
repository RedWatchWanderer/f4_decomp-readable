// Functions of Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef3700
namespace ns_hkbSenseHandleModifier_activate {
class hkbContext;
class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    __forceinline void clear()
    {
        m_frame = 0;
        m_rigidBody = static_cast<hkReferencedObject*>(0);
        m_character = 0;
        m_animationBoneIndex = -1;
    }
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;
};

class hkbSenseHandleModifier
{
public:
    virtual void activate(const hkbContext& context);

private:
    char m_pad0[0x50];
    hkbHandle m_handle;
    char m_pad1[0xd8 - 0x88];
    float m_distanceOut;
    char m_pad2[0xe7 - 0xdc];
    hkBool m_foundHandleOut;
    float m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
};

// src: PC_PDB_2019 0x141ef3700
void hkbSenseHandleModifier::activate(const hkbContext& context)
{
    m_distanceOut = 0.0f;
    m_foundHandleOut = false;
    m_timeSinceLastModify = 0.0f;
    m_rangeIndexForEventToSendNextUpdate = -1;
    m_handle.clear();
}
}   // namespace ns_hkbSenseHandleModifier_activate

// @f4 0x141ef37a0
namespace ns_hkbSenseHandleModifier_update {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0;
    uint8_t pada8[0x40];
    float me8;
    int mec;
};

struct Object2
{
    Object4* m0;
    void* m8;
    Object3* m10;
    uint8_t pad18[0x8];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0xf0];
    Object5* mf0;
};

struct Object4
{
    uint8_t pad0[0x80];
    void* m80;
    uint8_t pad88[0x30];
    void* mb8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct StackObj20
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

extern "C" Object* hkbBehaviorGraph_getNodeTemplate(Object*, Object*);
extern "C" void hkQueue_hkbEvent_enqueue(void*, void*);

void hkbSenseHandleModifier_update(Object* apArg1, Object2* apArg2, float apArg3)
{
    StackObj20 tmp;
    int rangeIndex = apArg1->mec;
    apArg1->me8 = apArg3 + apArg1->me8;
    if (rangeIndex != -1)
    {
        void* ranges = apArg1->ma0;
        __int64 byteOffset = ((__int64)rangeIndex) << 5;
        if ((*(int*)((uint8_t*)ranges + byteOffset)) != -1)
        {
            Object3* value3 = apArg2->m10;
            Object5* value5 = value3->mf0;
            void* value2 = apArg2->m8;
            if (value2 == 0)
            {
                value2 = apArg2->m0->m80;
            }
            void* value4 = apArg2->m20;
            if (value4 == 0)
            {
                value4 = apArg2->m0->mb8;
            }
            Object* result = hkbBehaviorGraph_getNodeTemplate((Object*)value2, apArg1);
            int eventId = (*(int*)((uint8_t*)ranges + byteOffset));
            void* eventData = (*(void**)((uint8_t*)ranges + byteOffset + 0x8));
            tmp.m0 = eventId;
            tmp.m8 = eventData;
            tmp.m10 = result;
            if (value5 != 0)
            {
                tmp.m0 = value5->vf4(eventId, eventData);
            }
            hkQueue_hkbEvent_enqueue(value4, &tmp);
        }
        apArg1->mec = 0xffffffff;
    }
}
}   // namespace ns_hkbSenseHandleModifier_update

// @f4 0x141ef3890
namespace ns_hkbSenseHandleModifier_deactivate {
// src: PC_PDB_2019 0x141ef3890

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    hkRefObj* m_pntr;
    void operator=(hkRefObj* p) {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = p;
    }
};

struct hkbSenseHandleModifier {
    uint8_t unk00[0x68];
    void* u68;
    hkRefPtr p70;
    void* u78;
    int16_t u80;
    uint8_t unk82[0x2E];
    hkRefPtr pB0;
    hkRefPtr pB8;
};

void target(hkbSenseHandleModifier* self, void* ctx) {
    self->u68 = nullptr;
    self->p70 = nullptr;
    self->u78 = nullptr;
    self->u80 = -1;
    self->pB8 = nullptr;
    self->pB0 = nullptr;
}
}   // namespace ns_hkbSenseHandleModifier_deactivate

// @f4 0x141ef3ad0
namespace ns_hkbSenseHandleModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbSenseHandleModifier_ctor_hkbSenseHandleModifier(uint64_t, uint64_t);

void hkbSenseHandleModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  hkbSenseHandleModifier_ctor_hkbSenseHandleModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbSenseHandleModifier_cloneNode

// @f4 0x141ef3c70
namespace ns_hkbSenseHandleModifier_computeSensorPosWS {
struct hkaSkeleton_s {
  uint8_t pad00[0x30];
  int32_t numBones;
};

struct hkbCharacterSetup_s {
  uint8_t pad00[0x20];
  hkaSkeleton_s *animationSkeleton;
};

struct hkbGeneratorOutputHeader_s {
  uint8_t pad00[0x14];
  int16_t worldFromModelOffset;
};

struct hkbGeneratorOutput_s {
  hkbGeneratorOutputHeader_s *tracks;
};

struct hkbRagdollInterface_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void *getRigidBodyOfBone(int boneIndex);
  virtual void v40();
  virtual void v48();
  virtual hkaSkeleton_s *getSkeleton();
};

struct hkLocalFrame_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void getNearbyFrames(const __m128 *target, float maxDist, void *collector);
};

struct hkbPhysicsInterface_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void v38();
  virtual void v40();
  virtual void v48();
  virtual void v50();
  virtual void v58();
  virtual void v60();
  virtual void v68();
  virtual void getRigidBodyTransform(void *rb, void *transformOut);
  virtual void v78();
  virtual hkLocalFrame_s *getLocalFrame(void *rb);
  virtual void v88();
  virtual void getRigidBodyLinearVelocity(void *rb, __m128 *velOut);
};

struct hkbCharacter_s {
  uint8_t pad00[0x30];
  hkbGeneratorOutput_s *worldFromModel;
  uint8_t pad38[0x10];
  hkbRagdollInterface_s *ragdollInterface;
  uint8_t pad50[0x28];
  hkbCharacterSetup_s *setup;
};

struct hkbContext_s {
  hkbCharacter_s *character;
  inline hkbRagdollInterface_s *getRagdollInterface() const {
    return character ? character->ragdollInterface : 0;
  }
};

struct hkbSenseHandleModifier_s {
  uint8_t pad00[0x90];
  __m128 sensorLocalOffset;
  uint8_t padA0[0x28];
  uint64_t sensorLocalFrameName;
  uint8_t padD0[0x10];
  int16_t sensorRagdollBoneIndex;
  int16_t sensorAnimationBoneIndex;
  uint8_t padE4;
  uint8_t extrapolateSensorPosition;
  uint8_t padE6[2];
  float timeSinceLastModify;
};

struct __declspec(align(16)) hkQsTransform_s {
  __m128 m[3];
};

struct __declspec(align(16)) hkTransform_s {
  __m128 m[4];
};

struct __declspec(align(16)) hkbClosestLocalFrameCollector_s {
  uint8_t pad00[0x20];
  void *closestLocalFrame;
  uint8_t pad28[0x68];
};

extern float real_7f7fffee;
extern void hkVector4f_setTransformedPos_hkTransformf_hkVector4f(__m128 *, const hkTransform_s *, const __m128 *);
extern void hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(__m128 *, const void *, const __m128 *);
extern hkbPhysicsInterface_s *hkbContext_getPhysicsInterface(const hkbContext_s *);
extern void hkbLodUtils_transformLocalBoneToModelBone(int, const hkbGeneratorOutput_s *, const hkaSkeleton_s *, hkQsTransform_s *);
extern void hkLocalFrame_getTransformToRoot(void *, hkTransform_s *);
extern void hkbClosestLocalFrameCollector_dtor(hkbClosestLocalFrameCollector_s *);
extern void hkbClosestLocalFrameCollector_ctor(hkbClosestLocalFrameCollector_s *, const char *);
extern void hkbClosestLocalFrameCollector_setRigidBody(hkbClosestLocalFrameCollector_s *, void *);

void hkbSenseHandleModifier_computeSensorPosWS(hkbSenseHandleModifier_s *self, const hkbContext_s *context, const hkbGeneratorOutput_s *genOutput, __m128 *sensorPosWSOut)
{
  hkaSkeleton_s *skeleton = context->character->setup->animationSkeleton;
  int16_t animBoneIndex = self->sensorAnimationBoneIndex;
  hkQsTransform_s transform;
  if ((animBoneIndex >= 0) && ((int)animBoneIndex < skeleton->numBones)) {
    hkbLodUtils_transformLocalBoneToModelBone((int)animBoneIndex, genOutput, skeleton, &transform);
    hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(sensorPosWSOut, &transform, &self->sensorLocalOffset);
    hkbGeneratorOutputHeader_s *hdr = genOutput->tracks;
    hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, sensorPosWSOut);
  }
  else {
    if (self->sensorRagdollBoneIndex >= 0) {
      hkbRagdollInterface_s *ragdoll = context->getRagdollInterface();
      hkbPhysicsInterface_s *physics = hkbContext_getPhysicsInterface(context);
      if (physics && ragdoll) {
        hkaSkeleton_s *ragdollSkel = ragdoll->getSkeleton();
        if ((self->sensorRagdollBoneIndex < (int16_t)ragdollSkel->numBones) &&
            (ragdoll->getRigidBodyOfBone(self->sensorRagdollBoneIndex) != 0)) {
          void *rb = ragdoll->getRigidBodyOfBone(self->sensorRagdollBoneIndex);
          physics->getRigidBodyTransform(rb, &transform);
          hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(sensorPosWSOut, &transform, &self->sensorLocalOffset);
          if ((self->sensorLocalFrameName & 0xfffffffffffffffeULL) != 0) {
            hkLocalFrame_s *localFrame = physics->getLocalFrame(rb);
            if (localFrame != 0) {
              hkbClosestLocalFrameCollector_s collector;
              hkbClosestLocalFrameCollector_ctor(&collector, (const char *)(self->sensorLocalFrameName & 0xfffffffffffffffeULL));
              hkbClosestLocalFrameCollector_setRigidBody(&collector, rb);
              localFrame->getNearbyFrames(&self->sensorLocalOffset, real_7f7fffee, &collector);
              if (collector.closestLocalFrame != 0) {
                hkTransform_s frameTransform;
                hkLocalFrame_getTransformToRoot(collector.closestLocalFrame, &frameTransform);
                hkVector4f_setTransformedPos_hkTransformf_hkVector4f(sensorPosWSOut, &frameTransform, &self->sensorLocalOffset);
                hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(sensorPosWSOut, &transform, sensorPosWSOut);
              }
              hkbClosestLocalFrameCollector_dtor(&collector);
            }
          }
          if (self->extrapolateSensorPosition != 0) {
            __m128 linVel;
            physics->getRigidBodyLinearVelocity(rb, &linVel);
            *sensorPosWSOut = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(self->timeSinceLastModify), linVel), *sensorPosWSOut);
          }
          return;
        }
      }
    }
    hkbGeneratorOutputHeader_s *hdr = context->character->worldFromModel->tracks;
    hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, &self->sensorLocalOffset);
  }
}
}   // namespace ns_hkbSenseHandleModifier_computeSensorPosWS
