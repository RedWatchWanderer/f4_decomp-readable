// Functions of Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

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
extern void hkbSenseHandleModifier_ctor(uint64_t, uint64_t);

void hkbSenseHandleModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  hkbSenseHandleModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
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
extern void hkVector4f_setTransformedPos_hkTransformf(__m128 *, const hkTransform_s *, const __m128 *);
extern void hkVector4f_setTransformedPos_hkQsTransformf(__m128 *, const void *, const __m128 *);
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
    hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWSOut, &transform, &self->sensorLocalOffset);
    hkbGeneratorOutputHeader_s *hdr = genOutput->tracks;
    hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, sensorPosWSOut);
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
          hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWSOut, &transform, &self->sensorLocalOffset);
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
                hkVector4f_setTransformedPos_hkTransformf(sensorPosWSOut, &frameTransform, &self->sensorLocalOffset);
                hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWSOut, &transform, sensorPosWSOut);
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
    hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, &self->sensorLocalOffset);
  }
}
}   // namespace ns_hkbSenseHandleModifier_computeSensorPosWS

// @f4 0x141ef4bc0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbSenseHandleModifier_senseInSkeleton {
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;

class hkLocalFrameCollector
{
public:
    virtual void v0();
};

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void getNearbyFrames(const hkVector4f& target, float maxDistance, hkLocalFrameCollector& collector) const;
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    void setCharacterAndBone(hkbCharacter* character, short animationBoneIndex);
};

struct hkaLocalFrameOnBone
{
    hkLocalFrame* m_localFrame;
    short m_boneIndex;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    char m_pad0[0x18 - 0x10];
    hkArray<short> m_parentIndices;
    char m_pad1[0x68 - 0x28];
    hkArray<hkaLocalFrameOnBone> m_localFrames;
};

class hkaSkeletonUtils
{
public:
    static void transformLocalBoneToModelBone(int boneIndex, const short* parentIndices, const hkQsTransformf* poseLocal, hkQsTransformf& boneModelOut);
};

struct hkbTrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
    char m_pad[2];
};

struct hkbTracks
{
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
    hkbTrackHeader m_trackHeaders[1];
};

class hkbGeneratorOutput
{
public:
    hkbTracks* m_tracks;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x20];
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter
{
public:
    char m_pad0[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
};

class hkbSenseHandleModifier
{
private:
    void senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector);
};

// src: PC_PDB_2019 0x141ef4bc0
void hkbSenseHandleModifier::senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector)
{
    const hkaSkeleton* skeleton = c.m_setup->m_animationSkeleton;
    if (skeleton && c.m_generatorOutput->m_tracks->m_numTracks > 2 && !(c.m_generatorOutput->m_tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        for (int i = 0; i < skeleton->m_localFrames.getSize(); ++i)
        {
            hkQsTransformf boneModel;
            const hkbTracks* tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* poseLocal = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[2].m_dataOffset);
            hkaSkeletonUtils::transformLocalBoneToModelBone(skeleton->m_localFrames[i].m_boneIndex, skeleton->m_parentIndices.begin(), poseLocal, boneModel);

            tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* worldFromModel = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[0].m_dataOffset);
            hkQsTransformf boneWorld;
            boneWorld.setMul(*worldFromModel, boneModel);

            hkVector4f localPos;
            localPos.setTransformedInversePos(boneWorld, sensorPosWS);
            collector.setCharacterAndBone(&c, skeleton->m_localFrames[i].m_boneIndex);
            skeleton->m_localFrames[i].m_localFrame->getNearbyFrames(localPos, maxDistance, collector);
        }
    }
}
}   // namespace ns_hkbSenseHandleModifier_senseInSkeleton
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ef5190
namespace ns_hkArrayUtil_destruct_hkbSenseHandleModifier_Range {
// src: PC_PDB_2019 0x141ef5190
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141ef5190
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_pad[8];
	RefHolder m_ref;
	char m_tail[0x10];
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbSenseHandleModifier_Range

// @f4 0x141ef52a0
namespace ns_hkbSenseHandleModifier_Range_ctor {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object2* hkbSenseHandleModifier_Range_ctor(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m0;
    apArg1->m8 = 0;
    apArg1->m0 = value;
    void* value3 = apArg2->m8;
    if (apArg2->m8 != 0)
    {
        void* value2 = apArg2->m8;
        HkAddReference(apArg2->m8);
        value3 = value2;
    }
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = value3;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_hkbSenseHandleModifier_Range_ctor

// @f4 0x141ef5360
namespace ns_hkArray_hkbSenseHandleModifier_Range_hkContainerHeapAllocator_dtor {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    __forceinline void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    __forceinline void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEventBase {
public:
    int m_id;                               // 00
    hkRefPtr<hkbEventPayload> m_payload;    // 08
};
class hkbEventProperty : public hkbEventBase {};
class hkbSenseHandleModifier {
public:
    struct Range {
        hkbEventProperty m_event;   // 00
        float m_minDistance;        // 10
        float m_maxDistance;        // 14
        bool m_ignoreHandle;        // 18
    };
};

// src: PC_PDB_2019 0x141ef5360
template <>
hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_hkbSenseHandleModifier_Range_hkContainerHeapAllocator_dtor

// @f4 0x141ef5440
namespace ns_hkbSenseHandleModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbSenseHandleModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbSenseHandleModifier_operator_new

// @f4 0x141ef5470
namespace ns_hkbSenseHandleModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbSenseHandleModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbSenseHandleModifier_operator_delete

// @f4 0x141ef5610
namespace ns_hkbSenseHandleModifier_Range_operator_assign {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        *this = rp.m_pntr;
    }

    T* m_pntr;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbSenseHandleModifier
{
public:
    struct Range
    {
        Range& operator=(const Range& __that);

        hkbEventProperty m_event;
        float            m_minDistance;
        float            m_maxDistance;
        hkBool           m_ignoreHandle;
    };
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x141ef5610
hkbSenseHandleModifier::Range& hkbSenseHandleModifier::Range::operator=(const Range& __that)
{
    m_event.m_id = __that.m_event.m_id;
    m_event.m_payload = __that.m_event.m_payload;
    m_minDistance = __that.m_minDistance;
    m_maxDistance = __that.m_maxDistance;
    m_ignoreHandle = __that.m_ignoreHandle;
    return *this;
}
}   // namespace ns_hkbSenseHandleModifier_Range_operator_assign

// @f4 0x141ef5700
namespace ns_hkbSenseHandleModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbSenseHandleModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbSenseHandleModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSenseHandleModifier_scalar_deleting_dtor

// @f4 0x141ef5760
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkbSenseHandleModifier {
public:
    struct Range {
        uint64_t m_unk00;
        hkRefPtr<hkReferencedObject> m_event;   // 08
        uint64_t m_unk10;
        uint64_t m_unk18;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ef5760
template <>
void hkArrayBase<hkbSenseHandleModifier::Range>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkbSenseHandleModifier::Range));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clearAndDeallocate

// @f4 0x141ef5840
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbSenseHandleModifier_Range_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_reserve

// @f4 0x141ef5890
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141ef5890
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141ef5890
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbSenseHandleModifier
{
public:
    struct Range
    {
        hkbEventProperty m_event;
        float            m_minDistance;
        float            m_maxDistance;
        hkBool           m_ignoreHandle;
    };
};

template void hkArrayBase<hkbSenseHandleModifier::Range>::clear();
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clear

// @f4 0x141ef5940
namespace ns_hkArray_clearAndDeallocate_hkbSenseHandleModifier {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkxMaterial : public hkReferencedObject
{
};

struct Range
{
    ~Range()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    char pad00[8];
    hkxMaterial* m_pntr;    // 0x08
    char pad10[0x20 - 0x10];
};

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_clearAndDeallocate_hkbSenseHandleModifier();

    Range* m_data;   // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

void hkArray::hkArray_clearAndDeallocate_hkbSenseHandleModifier()
{
    Range* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Range();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator_s_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * 32);
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbSenseHandleModifier

// @f4 0x141ef5a10
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_copy {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbEventPayload : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    void operator=(const hkRefPtr<T>& p)
    {
        T* e = p.m_pntr;
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

struct hkBool
{
    char m_bool;
};

class hkbEventBase
{
public:
    int m_id;                               // 0x00
    hkRefPtr<hkbEventPayload> m_payload;    // 0x08
};

class hkbEventProperty : public hkbEventBase
{
};

namespace hkbSenseHandleModifier
{
    struct Range
    {
        hkbEventProperty m_event;   // 0x00
        float m_minDistance;        // 0x10
        float m_maxDistance;        // 0x14
        hkBool m_ignoreHandle;      // 0x18
    };
}

template <class T>
struct hkArrayBase
{
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ef5a10
template <>
void hkArrayBase<hkbSenseHandleModifier::Range>::copy(hkbSenseHandleModifier::Range* dst, const hkbSenseHandleModifier::Range* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i].m_event.m_id = src[i].m_event.m_id;
        dst[i].m_event.m_payload = src[i].m_event.m_payload.m_pntr;
        dst[i].m_minDistance = src[i].m_minDistance;
        dst[i].m_maxDistance = src[i].m_maxDistance;
        dst[i].m_ignoreHandle = src[i].m_ignoreHandle;
    }
}
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_copy

// @f4 0x141ef5c70
namespace ns_hkbSenseHandleModifier_senseInRigidBody {
struct Local20 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Local30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Result;
struct Arg6;

struct Arg2 {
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
    virtual void unk70(void* arg, Local30* out);
    virtual void unk78();
    virtual Result* unk80(void* arg);
};

struct Result {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(Local20* out, float value, Arg6* extra);
};

void hkVector4f_setTransformedInversePos_hkQsTransformf(Local20* out, Local30* in, void* context);
void hkbClosestLocalFrameCollector_setRigidBody(Arg6* extra, void* target);

void hkbSenseHandleModifier_senseInRigidBody(void* arg1, Arg2* arg2, void* arg3, float arg4, void* arg5, Arg6* arg6)
{
    Local20 local20;
    Local30 local30;
    if (arg5 != 0) {
        arg2->unk70(arg5, &local30);
        Result* result = arg2->unk80(arg5);
        hkVector4f_setTransformedInversePos_hkQsTransformf(&local20, &local30, arg3);
        if (result != 0) {
            hkbClosestLocalFrameCollector_setRigidBody(arg6, arg5);
            result->unk38(&local20, arg4, arg6);
        }
    }
}
}   // namespace ns_hkbSenseHandleModifier_senseInRigidBody
