// Functions of Havok/behavior/behavior/generator/clip/hkbClipGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <new>
#include <cstdint>
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1418aa030
namespace ns_hkbClipTrigger_ctor_hkFinishLoadedObjectFlag {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* hkbClipTrigger_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}
}   // namespace ns_hkbClipTrigger_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418ab260
namespace ns_hkbClipGenerator_deactivate {
// Havok Behavior / Animation types the shared headers do not carry yet (layouts from the 2019 development symbols).
class hkbClipGenerator;

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
};

class hkbClipTriggerArray : public hkReferencedObject
{
};

class hkaAnimationBinding;

class hkaAnimationControl : public hkReferencedObject
{
public:
    void setAnimationBinding(const hkaAnimationBinding* binding);   // 0x1419ab9c0

    hkUint64 unk10;                                             // 0x10
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30
    hkRefPtr<const hkaAnimationBinding> m_animationBinding;    // 0x38
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

// The clip loader interface of the animation file manager; virtual slots in the order of the game's table.
class hkbAnimationBindingWithTriggers;

class IAnimationClipLoaderSingleton
{
public:
    virtual ~IAnimationClipLoaderSingleton() {}
    virtual hkbAnimationBindingWithTriggers* getClipGeneratorBinding(const hkbContext& context, hkbClipGenerator& generator) = 0;   // slot 1
    virtual hkbAnimationBindingWithTriggers* getBindingForDynamicClip(const hkbContext& context, hkbClipGenerator& generator) = 0;   // slot 2
    virtual void deactivateDynamicClip(const hkbContext& context, hkbClipGenerator& generator) = 0;   // slot 3
};

extern IAnimationClipLoaderSingleton* IAnimationClipLoaderSingleton_pInstance;

// A sink the clip generator tells about its deactivation; nothing registers one in this build.
class ClipGeneratorDeactivateListenerStandin
{
public:
    virtual ~ClipGeneratorDeactivateListenerStandin() {}
    virtual void clipGeneratorDeactivated(hkbClipGenerator* generator, const hkbContext& context) = 0;   // slot 1
};

extern ClipGeneratorDeactivateListenerStandin* ISynchronizedAnimationSingleton_pInstance;

class hkbClipGenerator : public hkReferencedObject
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3
    };

    virtual void deactivate(const hkbContext& context);

private:
    void deactivateInternal();   // 0x1418ae060

public:
    hkUint64 unk10;                                             // 0x10 (hkbBindable / hkbNode / hkbGenerator base)
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30: 4 = clip binding, 8 = dynamic clip (animation file manager)
    hkUint64 unk38;                                             // 0x38
    hkUint64 unk40;                                             // 0x40
    hkUint64 unk48;                                             // 0x48
    hkUint64 unk50;                                             // 0x50
    hkUint64 unk58;                                             // 0x58
    hkUint64 unk60;                                             // 0x60
    hkUint64 unk68;                                             // 0x68
    hkUint64 unk70;                                             // 0x70
    hkUint64 unk78;                                             // 0x78
    hkUint64 unk80;                                             // 0x80
    hkStringPtr m_animationBundleName;                          // 0x88
    hkStringPtr m_animationName;                                // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                   // 0x98
    hkUint32 m_userPartitionMask;                               // 0xa0
    hkReal m_cropStartAmountLocalTime;                          // 0xa4
    hkReal m_cropEndAmountLocalTime;                            // 0xa8
    hkReal m_startTime;                                         // 0xac
    hkReal m_playbackSpeed;                                     // 0xb0
    hkReal m_enforcedDuration;                                  // 0xb4
    hkReal m_userControlledTimeFraction;                        // 0xb8
    hkInt16 m_animationBindingIndex;                            // 0xbc
    hkEnum<PlaybackMode, hkInt8> m_mode;                        // 0xbe
    hkInt8 m_flags;                                             // 0xbf
    hkArray<hkUint8> m_animDatas;                               // 0xc0 (hkaAnimationSampleOnlyJob::AnimationData)
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;    // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;           // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;         // 0xe0
    hkaAnimationBinding* m_binding;                             // 0xe8
    int m_numAnimationTracks;                                   // 0xf0
    hkUint32 unkF4;                                             // 0xf4
    hkQsTransformf m_extractedMotion;                           // 0x100
    hkArray<hkVector4f, hkContainerHeapAllocator> m_echos;      // 0x130 (hkbClipGenerator::Echo, 16 bytes)
    hkReal m_localTime;                                         // 0x140
    hkReal m_time;                                              // 0x144
    hkReal m_previousUserControlledTimeFraction;                // 0x148
    int m_bufferSize;                                           // 0x14c
    hkBool m_atEnd;                                             // 0x150
    hkBool m_ignoreStartTime;                                   // 0x151
    hkBool m_pingPongBackward;                                  // 0x152
};

static_assert(sizeof(hkbClipGenerator) == 352, "hkbClipGenerator layout");
static_assert(offsetof(hkbClipGenerator, m_triggers) == 0x98, "layout");
static_assert(offsetof(hkbClipGenerator, m_animationBindingIndex) == 0xbc, "layout");
static_assert(offsetof(hkbClipGenerator, m_animationControl) == 0xd0, "layout");
static_assert(offsetof(hkbClipGenerator, m_originalTriggers) == 0xd8, "layout");
static_assert(offsetof(hkbClipGenerator, m_mapperData) == 0xe0, "layout");
static_assert(offsetof(hkbClipGenerator, m_binding) == 0xe8, "layout");
static_assert(offsetof(hkbClipGenerator, m_echos) == 0x130, "layout");
static_assert(sizeof(hkQsTransformf) == 48, "layout");

// src: PC_PDB_2019 0x1418ab260
void hkbClipGenerator::deactivate(const hkbContext& context)
{
    // Q14: The body runs inside a loop that runs once; its check before the first parameter read keeps the home
    // slots of this and context for the register saves (rbp, rdi), as in the game's frame.
    int once = 1;
    while (once--)
    {
        if (m_animationControl != nullptr && m_animationControl->m_animationBinding != nullptr)
        {
            deactivateInternal();

            m_echos.setSize(0);

            if (m_mapperData != nullptr)
            {
                m_mapperData->removeReference();
                m_mapperData = nullptr;
            }

            if (m_animationBindingIndex == -2)
            {
                m_animationControl->setAnimationBinding(nullptr);
                m_animationBindingIndex = -1;
            }
            else if (m_animationBindingIndex != -1)
            {
                m_animationControl = nullptr;
            }

            m_triggers = m_originalTriggers;
            m_originalTriggers = nullptr;
            m_binding = nullptr;

            if (ClipGeneratorDeactivateListenerStandin* listener = ISynchronizedAnimationSingleton_pInstance)
            {
                listener->clipGeneratorDeactivated(this, context);
            }

            if (m_animationControl != nullptr)
            {
                m_animationControl->setAnimationBinding(nullptr);
            }

            if (unk30 == 8)
            {
                IAnimationClipLoaderSingleton* loader = IAnimationClipLoaderSingleton_pInstance;
                if (loader != nullptr)
                {
                    loader->deactivateDynamicClip(context, *this);
                }
            }
        }
    }
}
}   // namespace ns_hkbClipGenerator_deactivate

// @f4 0x1418ab4f0
namespace ns_hkbClipGenerator_isValid {
class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    char m_pad[0x4];
    float m_duration;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    char m_pad0[0x8];
    hkaAnimation* m_animation;
    hkArray<hkInt16> m_transformTrackToBoneIndices;
    hkArray<hkInt16> m_floatTrackToFloatSlotIndices;
    hkArray<hkInt16> m_partitionIndices;
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    char m_pad[0x28];
    hkaAnimationBinding* m_binding;
};

class hkaPartitionedAnimationUtility
{
public:
    static bool hasValidPartitions(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton);
};

class hkbCharacterSetup
{
public:
    char m_pad[0x20];
    hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter
{
public:
    char m_pad[0x78];
    hkbCharacterSetup* m_setup;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

extern const char str_The_animation_has_not_been_loaded[];
extern const char str_The_mode_is_invalid[];
extern const char str_User_Partition_is_not_present_in_the_ani[];
extern const char str_Animations_using_partitions_must_have_an[];
extern const char str_Animation_has_invalid_partition_indices[];
extern const char str_The_clip_is_cropped_to_a_duration_of_zer[];

class hkbClipGenerator
{
public:
    bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    char m_pad0[0x50];
    hkbGeneratorPartitionInfo m_partitionInfo;
    char m_pad1[0xa0 - 0x50 - sizeof(hkbGeneratorPartitionInfo)];
    hkUint32 m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    char m_pad2[0xbc - 0xac];
    hkInt16 m_animationBindingIndex;
    hkInt8 m_mode;
    char m_pad3[0xd0 - 0xbf];
    hkaDefaultAnimationControl* m_animationControl;
};

// src: PC_PDB_2019 0x1418ab4f0
bool hkbClipGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_animationControl == 0 && m_animationBindingIndex == -1)
    {
        errorString = str_The_animation_has_not_been_loaded;
        return false;
    }

    if ((unsigned char)m_mode <= 4)
    {
    if (m_animationControl != 0)
    {
        const hkaAnimationBinding* binding = m_animationControl->m_binding;
        if (binding != 0)
        {
            if (binding->m_partitionIndices.getSize() > 0)
            {
                int mask = m_userPartitionMask;
                if (mask != 0)
                {
                    for (hkInt16 i = 0; i < 32; i++)
                    {
                        if ((mask & 1) && m_partitionInfo.m_numMaxPartitions > 0)
                        {
                            const long long bit = i;
                            if (!((m_partitionInfo.m_partitionMask[bit >> 5] >> ((int)bit & 31)) & 1))
                            {
                                errorString = str_User_Partition_is_not_present_in_the_ani;
                                return false;
                            }
                        }
                        mask >>= 1;
                    }
                }

                const int count = binding->m_transformTrackToBoneIndices.getSize();
                for (int i = 0; i < count; i++)
                {
                    if (i != binding->m_transformTrackToBoneIndices[i])
                    {
                        errorString = str_Animations_using_partitions_must_have_an;
                        return false;
                    }
                }

                if (character != 0 && character->m_setup != 0 && character->m_setup->m_animationSkeleton != 0)
                {
                    if (!hkaPartitionedAnimationUtility::hasValidPartitions(*binding, *character->m_setup->m_animationSkeleton))
                    {
                        errorString = str_Animation_has_invalid_partition_indices;
                        return false;
                    }
                }
            }

            if (!(binding->m_animation->m_duration - (m_cropStartAmountLocalTime + m_cropEndAmountLocalTime) > 0.0f))
            {
                errorString = str_The_clip_is_cropped_to_a_duration_of_zer;
                return false;
            }
        }
    }
    return true;
    }

    errorString = str_The_mode_is_invalid;
    return false;
}
}   // namespace ns_hkbClipGenerator_isValid

// @f4 0x1418ab6a0
namespace ns_hkbClipGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbClipGenerator_ctor(uint64_t, uint64_t);

void hkbClipGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x160));
  if (value1 == 0) {
    return;
  }
  hkbClipGenerator_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbClipGenerator_cloneNode

// @f4 0x1418abdc0
namespace ns_hkbClipGenerator_setLocalTime {
class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;          // 0x10
    hkReal m_duration;   // 0x14
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;   // 0x18
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    hkReal m_localTime;                                 // 0x10
    hkReal m_weight;                                    // 0x14
    hkArray<hkUint8> m_transformTrackWeights;           // 0x18
    hkArray<hkUint8> m_floatTrackWeights;               // 0x28
    hkRefPtr<const hkaAnimationBinding> m_binding;      // 0x38
    hkUint64 unk40;                                     // 0x40
    hkUint64 unk48;                                     // 0x48
    hkUint64 unk50;                                     // 0x50
    hkUint64 unk58;                                     // 0x58
    hkUint64 unk60;                                     // 0x60
    hkUint64 unk68;                                     // 0x68
    hkUint64 unk70;                                     // 0x70
    hkUint64 unk78;                                     // 0x78
    hkUint64 unk80;                                     // 0x80
    hkUint64 unk88;                                     // 0x88
    hkUint64 unk90;                                     // 0x90
    hkUint32 unk98;                                     // 0x98
    hkReal m_cropStartAmountLocalTime;                  // 0x9c
    hkReal m_cropEndAmountLocalTime;                    // 0xa0

    __forceinline const hkaAnimationBinding* getAnimationBinding() const
    {
        return m_binding;
    }

    __forceinline hkReal getLocalTime() const
    {
        return m_localTime;
    }

    __forceinline void setLocalTime(hkReal t)
    {
        m_localTime = t;
    }

    __forceinline hkReal getCropStartAmountLocalTime() const
    {
        return m_cropStartAmountLocalTime;
    }

    __forceinline void setCropStartAmountLocalTime(hkReal cropStartAmountLocalTime)
    {
        m_cropStartAmountLocalTime = cropStartAmountLocalTime;
        if (m_localTime < m_cropStartAmountLocalTime)
        {
            m_localTime = m_cropStartAmountLocalTime;
        }
    }

    __forceinline void setCropEndAmountLocalTime(hkReal cropEndAmountLocalTime)
    {
        if (m_binding != 0 && m_binding->m_animation != 0)
        {
            m_cropEndAmountLocalTime = cropEndAmountLocalTime;
            m_localTime = hkMath::min2(m_localTime, m_binding->m_animation->m_duration - m_cropEndAmountLocalTime);
        }
    }
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlMapperData;

class hkbClipGenerator : public hkReferencedObject
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3
    };

    enum ClipFlags
    {
        FLAG_CONTINUE_MOTION_AT_END = 1,
        FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE = 2
    };

    virtual void setLocalTime(const hkbContext& context, hkReal seconds);
    hkReal getDurationLocalTime() const;

private:
    hkReal computeSpeed() const;
    hkReal computeStartTime() const;

public:
    hkUint64 unk10;                                             // 0x10 (hkbBindable / hkbNode / hkbGenerator base)
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30
    hkUint64 unk38;                                             // 0x38
    hkUint64 unk40;                                             // 0x40
    hkUint64 unk48;                                             // 0x48
    hkUint64 unk50;                                             // 0x50
    hkUint64 unk58;                                             // 0x58
    hkUint64 unk60;                                             // 0x60
    hkUint64 unk68;                                             // 0x68
    hkUint64 unk70;                                             // 0x70
    hkUint64 unk78;                                             // 0x78
    hkUint64 unk80;                                             // 0x80
    hkStringPtr m_animationBundleName;                          // 0x88
    hkStringPtr m_animationName;                                // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                   // 0x98
    hkUint32 m_userPartitionMask;                               // 0xa0
    hkReal m_cropStartAmountLocalTime;                          // 0xa4
    hkReal m_cropEndAmountLocalTime;                            // 0xa8
    hkReal m_startTime;                                         // 0xac
    hkReal m_playbackSpeed;                                     // 0xb0
    hkReal m_enforcedDuration;                                  // 0xb4
    hkReal m_userControlledTimeFraction;                        // 0xb8
    hkInt16 m_animationBindingIndex;                            // 0xbc
    hkEnum<PlaybackMode, hkInt8> m_mode;                        // 0xbe
    hkInt8 m_flags;                                             // 0xbf
    hkArray<hkUint8> m_animDatas;                               // 0xc0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;    // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;           // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;         // 0xe0
    hkaAnimationBinding* m_binding;                             // 0xe8
    int m_numAnimationTracks;                                   // 0xf0
    hkQsTransformf m_extractedMotion;                           // 0x100
    hkArray<hkUint8> m_echos;                                   // 0x130
    hkReal m_localTime;                                         // 0x140
    hkReal m_time;                                              // 0x144
    hkReal m_previousUserControlledTimeFraction;                // 0x148
    int m_bufferSize;                                           // 0x14c
    hkBool m_atEnd;                                             // 0x150
    hkBool m_ignoreStartTime;                                   // 0x151
    hkBool m_pingPongBackward;                                  // 0x152
};

// src: PC_PDB_2019 0x1418abdc0
void hkbClipGenerator::setLocalTime(const hkbContext& context, hkReal seconds)
{
    // Q14: Guard entry with a folded hkBool check so parameter home slots stay reserved during temp
    // packing, placing rdi in [rsp+0x60] and the min2/max2 temps in [rsp+0x78] and [rsp+0x20].
    if (hkBool(false))
        return;

    if (m_animationControl != 0 && m_animationControl->getAnimationBinding() != 0)
    {
        m_animationControl->setCropStartAmountLocalTime(m_cropStartAmountLocalTime);
        m_animationControl->setCropEndAmountLocalTime(m_cropEndAmountLocalTime);

        hkReal localTime = hkMath::fabs(computeSpeed()) * seconds;
        localTime += computeStartTime();

        const bool pingPong = (m_mode == MODE_PING_PONG) && ((m_flags & FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE) == 0);
        m_pingPongBackward = false;

        hkReal duration = getDurationLocalTime();
        if (pingPong)
        {
            duration *= 2.0f;
        }

        if (localTime > duration)
        {
            localTime -= hkMath::floor(localTime / duration) * duration;
        }

        localTime = hkMath::max2(localTime, 0.0f);

        if (pingPong && localTime > duration * 0.5f)
        {
            m_pingPongBackward = true;
            localTime = duration - localTime;
        }

        if (m_playbackSpeed < 0.0f)
        {
            localTime = duration - localTime;
        }

        localTime += m_animationControl->getCropStartAmountLocalTime();
        m_localTime = localTime;
        m_animationControl->setLocalTime(localTime);
        m_ignoreStartTime = true;
    }
}
}   // namespace ns_hkbClipGenerator_setLocalTime

// @f4 0x1418ac5f0
namespace ns_hkbClipGenerator_setAnimationControl {
struct Object;

struct Object
{
    uint8_t pad0[0xbc];
    short mbc; // +0xbc
    uint8_t padbe[0x12];
    void* md0; // +0xd0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        int oldVal, newVal;
        long* word = (long*)&o->m8;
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
        int oldVal, newVal;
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

void hkbClipGenerator_setAnimationControl(Object* apArg1, void* apArg2)
{
    if (apArg2)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->md0)
    {
        auto t1 = apArg1->md0;
        HkRemoveReference(t1);
    }
    (&apArg1->md0)[0] = apArg2;
    apArg1->mbc = 0xffffu;
}
}   // namespace ns_hkbClipGenerator_setAnimationControl

// @f4 0x1418ac690
namespace ns_hkbClipGenerator_getDurationLocalTime {
class hkbClipGenerator;
class hkbClipGenerator {
public:
    float getDurationLocalTime() const;
};

// src: PC_PDB_2019 0x1418ac690
float hkbClipGenerator::getDurationLocalTime() const
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    float v2;

    if ((*(int64_t *)(self + 0xd0) != 0) && (v1 = *(int64_t *)(*(int64_t *)(self + 0xd0) + 0x38), v1 != 0)) {
        v1 = *(int64_t *)(v1 + 0x18);
        if (v1 != 0) {
            v2 = *(float *)(v1 + 0x14);
        }
        else {
            v2 = 0.01333f;
        }
        v2 = v2 - (*(float *)(self + 0xa8) + *(float *)(self + 0xa4));
        if (!(0.0f <= v2)) {
            v2 = 0.0f;
        }
        return v2;
    }
    return 0.0f;
}
}   // namespace ns_hkbClipGenerator_getDurationLocalTime

// @f4 0x1418ac940
namespace ns_hkbClipGenerator_removeAnnotationTriggers {
class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty() { m_id = -1; m_payload = 0; }
    __forceinline hkbEventProperty(const hkbEventProperty& e)
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline ~hkbEventProperty() { setPayload(0); }
    __forceinline void setPayload(hkbEventPayload* payload)
    {
        if (payload) payload->addReference();
        if (m_payload) m_payload->removeReference();
        m_payload = payload;
    }
};

class hkbClipTrigger
{
public:
    __forceinline hkbClipTrigger() : m_localTime(0.0f), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false) {}
    hkbClipTrigger& operator=(const hkbClipTrigger& t);
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator
{
public:
    void removeAnnotationTriggers();
    char m_pad[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
};

// src: PC_PDB_2019 0x1418ac940
void hkbClipGenerator::removeAnnotationTriggers()
{
    if (m_triggers.val())
    {
        hkArray<hkbClipTrigger>& triggers = m_triggers->m_triggers;
        int i = 0;
        int numKept = 0;
        const int count = triggers.getSize();
        for (; i < count; i++)
        {
            if (!triggers[i].m_isAnnotation)
            {
                if (i != numKept)
                {
                    triggers[numKept] = triggers[i];
                }
                numKept++;
            }
        }
        triggers.setSize(numKept);
    }
}
}   // namespace ns_hkbClipGenerator_removeAnnotationTriggers

// @f4 0x1418acae0
namespace ns_hkbClipGenerator_computeAnimationData {
class hkbContext;

// src: PC_PDB_2019 (hkbClipGenerator), 352 bytes
class hkbClipGenerator {
public:
    void computeAnimationData(const hkbContext& context, int numPoseLocal);
};

// The base clip generator has no animation data to compute.
// src: PC_PDB_2019 0x1418acae0
void hkbClipGenerator::computeAnimationData(const hkbContext& context, int numPoseLocal)
{
}
}   // namespace ns_hkbClipGenerator_computeAnimationData

// @f4 0x1418acc70
namespace ns_hkbClipGenerator_setLocalLocalTime {
class hkbClipGenerator
{
public:
    void setLocalLocalTime(float localTime);

    char m_generatorData[320];
    float m_localTime;
};

// Stores the clip's local playback time.
// (The 2019 symbols put getLocalLocalTime here, but this code is a setter.)
void hkbClipGenerator::setLocalLocalTime(float localTime)
{
    m_localTime = localTime;
}
}   // namespace ns_hkbClipGenerator_setLocalLocalTime

// @f4 0x1418acc80
namespace ns_hkbClipGenerator_getLocalLocalTime {
struct Object;

struct Object
{
    uint8_t pad0[0x140];
    float m140; // +0x140
};


float hkbClipGenerator_getLocalLocalTime(Object* apArg1)
{
    return apArg1->m140;
}
}   // namespace ns_hkbClipGenerator_getLocalLocalTime

// @f4 0x1418acc90
namespace ns_hkbClipGenerator_processCyclicTriggers {
class hkbEventQueue;
class hkbContext;

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<int> m_triggers;
};

class hkaDefaultAnimationControl
{
public:
    char m_controlData[0x9c];
    float m_cropStartAmountLocalTime;
};

class hkbClipGenerator
{
public:
    void processCyclicTriggers(float beginLocalTime, float endLocalTime, int loops, hkbEventQueue& eventQueue, const hkbContext& context);
    float getDurationLocalTime() const;
private:
    void processCyclicTriggersNoLoop(float beginLocalTime, float endLocalTime, bool endInclusive, hkbEventQueue& eventQueue, const hkbContext& context);
    float computeSpeed() const;

    char m_pad0[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    char m_pad1[0xbe - 0xa0];
    signed char m_mode;
    signed char m_flags;
    char m_pad2[0xd0 - 0xc0];
    hkaDefaultAnimationControl* m_animationControl;
    char m_pad3[0x150 - 0xd8];
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1418acc90
void hkbClipGenerator::processCyclicTriggers(float beginLocalTime, float endLocalTime, int loops, hkbEventQueue& eventQueue, const hkbContext& context)
{
    if (m_triggers && m_triggers->m_triggers.getSize() > 0)
    {
        hkBool pingPongBackward = m_pingPongBackward;
        int absLoops = abs(loops);
        if (absLoops == 0)
        {
            processCyclicTriggersNoLoop(beginLocalTime, endLocalTime, (bool)m_atEnd, eventQueue, context);
        }
        else
        {
            float startTime = m_animationControl->m_cropStartAmountLocalTime;
            float endTime = getDurationLocalTime() + startTime;
            if (computeSpeed() > 0.0f)
                processCyclicTriggersNoLoop(beginLocalTime, endTime, true, eventQueue, context);
            else
                processCyclicTriggersNoLoop(beginLocalTime, startTime, true, eventQueue, context);
            if (m_mode == 3)
            {
                m_pingPongBackward = !m_pingPongBackward;
            }
            for (int i = 1; i < absLoops; i++)
            {
                if (computeSpeed() > 0.0f)
                {
                    processCyclicTriggersNoLoop(m_animationControl->m_cropStartAmountLocalTime, endTime, true, eventQueue, context);
                }
                else
                {
                    processCyclicTriggersNoLoop(endTime, m_animationControl->m_cropStartAmountLocalTime, true, eventQueue, context);
                }
                if (m_mode == 3)
                {
                    m_pingPongBackward = !m_pingPongBackward;
                }
            }
            if (computeSpeed() > 0.0f)
                processCyclicTriggersNoLoop(m_animationControl->m_cropStartAmountLocalTime, endLocalTime, (bool)m_atEnd, eventQueue, context);
            else
                processCyclicTriggersNoLoop(endTime, endLocalTime, (bool)m_atEnd, eventQueue, context);
        }
        m_pingPongBackward = pingPongBackward;
    }
}
}   // namespace ns_hkbClipGenerator_processCyclicTriggers

// @f4 0x1418aceb0
namespace ns_hkbClipGenerator_processAcyclicTriggers {
// src: rebuilt from the listing and PDB layouts

template<class T0> class hkQueue;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkClass;
class hkCriticalSection;
struct hkJob;
class hkPseudoRandomGenerator;
class hkSemaphore;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnimationBinding;
class hkaAnimationControl;
class hkaAnimationControlListener;
class hkaAnimationSampleAndCombineJobBase;
class hkaAnimationSampleOnlyJob;
class hkaAnnotationTrack;
class hkaBoneAttachment;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
struct hkaJobDoneNotifier;
class hkaRaycastInterface;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;
class hkbAnimationBindingSet;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbClipGenerator;
class hkbClipTrigger;
class hkbClipTriggerArray;
class hkbContext;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventProperty;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbReferencedGeneratorSyncInfo;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
class hkbWorld;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;
    enum AnimationType {};   // enumerators are not in the PDB facts
    struct DataChunk
    {
        const unsigned char* m_data;   // 0x0
        unsigned int m_size;   // 0x8
    };
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
struct hkaJobDoneNotifier
{
    hkSemaphore* m_semaphore;   // 0x0
    unsigned int* m_flag;   // 0x8
};
class hkaAnimationSampleAndCombineJobBase : public hkJob
{
public:
    unsigned int m_bufferSize;   // 0x10
    hkaJobDoneNotifier m_jobDoneNotifier;   // 0x18
    unsigned char pad_0028[0x8];
};
class hkaAnimationSampleOnlyJob : public hkaAnimationSampleAndCombineJobBase
{
public:
    struct AnimationData;
    struct AnimationData
    {
        unsigned int m_frameIndex;   // 0x0
        float m_frameDelta;   // 0x4
        unsigned int m_maxTransformTrack;   // 0x8
        unsigned int m_maxFloatTrack;   // 0xc
        const hkaAnimation* m_animationOnCPU;   // 0x10
        hkaAnimation::AnimationType m_animationType;   // 0x18
        hkaAnimation::DataChunk m_chunks[11];   // 0x20
        int m_numValidChunks;   // 0xd0
        hkQsTransformf* m_poseOut;   // 0xd8
        float* m_floatSlotsOut;   // 0xe0
        unsigned char pad_00e8[0x8];
    };
    hkaAnimationSampleOnlyJob::AnimationData* m_animData;   // 0x30
    int m_numAnims;   // 0x38
};
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];   // 0x0
    unsigned int m_partitionMask[1];   // 0x20
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
};
class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();   // slot 0 (+0x0)
    virtual void collectBindables(hkbBindableCollector & collector);   // slot 4 (+0x20)
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior, bool reverse);   // slot 5 (+0x28)
    virtual void copyVariableToEnable(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior);   // slot 6 (+0x30)
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
class hkbClipGenerator : public hkbGenerator
{
public:
    struct Echo;
    enum PlaybackMode {};   // enumerators are not in the PDB facts
    struct Echo
    {
        float m_offsetLocalTime;   // 0x0
        float m_weight;   // 0x4
        float m_dwdt;   // 0x8
        unsigned char pad_000c[0x4];
    };
private:
    void processAcyclicTriggers(float beginTime, float endTime, hkbEventQueue & eventQueue, hkbContext const & context);   // the target
public:
    hkStringPtr m_animationBundleName;   // 0x88
    hkStringPtr m_animationName;   // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;   // 0x98
    unsigned int m_userPartitionMask;   // 0xa0
    float m_cropStartAmountLocalTime;   // 0xa4
    float m_cropEndAmountLocalTime;   // 0xa8
    float m_startTime;   // 0xac
    float m_playbackSpeed;   // 0xb0
    float m_enforcedDuration;   // 0xb4
    float m_userControlledTimeFraction;   // 0xb8
    short m_animationBindingIndex;   // 0xbc
    hkEnum<hkbClipGenerator::PlaybackMode,signed char> m_mode;   // 0xbe
    char m_flags;   // 0xbf
    hkArray<hkaAnimationSampleOnlyJob::AnimationData,hkContainerHeapAllocator> m_animDatas;   // 0xc0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;   // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;   // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;   // 0xe0
    hkaAnimationBinding* m_binding;   // 0xe8
    int m_numAnimationTracks;   // 0xf0
    hkQsTransformf m_extractedMotion;   // 0x100
    hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator> m_echos;   // 0x130
    float m_localTime;   // 0x140
    float m_time;   // 0x144
    float m_previousUserControlledTimeFraction;   // 0x148
    int m_bufferSize;   // 0x14c
    hkBool m_atEnd;   // 0x150
    hkBool m_ignoreStartTime;   // 0x151
    hkBool m_pingPongBackward;   // 0x152
};
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    struct Binding
    {
        enum BindingType {};   // enumerators are not in the PDB facts
        enum InternalBindingFlags {};   // enumerators are not in the PDB facts
        hkStringPtr m_memberPath;   // 0x0
        const hkClass* m_memberClass;   // 0x8
        int m_offsetInObjectPlusOne;   // 0x10
        int m_offsetInArrayPlusOne;   // 0x14
        int m_rootVariableIndex;   // 0x18
        int m_variableIndex;   // 0x1c
        char m_bitIndex;   // 0x20
        hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char> m_bindingType;   // 0x21
        hkEnum<hkClassMember::Type,unsigned char> m_memberType;   // 0x22
        char m_variableType;   // 0x23
        hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char> m_flags;   // 0x24
    };
    virtual ~hkbVariableBindingSet();   // slot 0 (+0x0)
    hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;   // 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25
};
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    hkbNode * getNodeTemplate(hkbNode const * nodeClone) const;   // callee 0x14173dbe0
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
class hkbClipTriggerArray : public hkReferencedObject
{
public:
    virtual ~hkbClipTriggerArray();   // slot 0 (+0x0)
    hkArray<hkbClipTrigger,hkContainerHeapAllocator> m_triggers;   // 0x10
};
class hkbEventBase
{
public:
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
class hkbEventProperty : public hkbEventBase
{
public:
};
class hkbClipTrigger
{
public:
    float m_localTime;   // 0x0
    hkbEventProperty m_event;   // 0x8
    hkBool m_relativeToEndOfClip;   // 0x18
    hkBool m_acyclic;   // 0x19
    hkBool m_isAnnotation;   // 0x1a
};
class hkSemaphore
{
public:
    void* m_semaphore;   // 0x0
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};
class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;   // 0x10
    float m_weight;   // 0x14
    hkArray<unsigned char,hkContainerHeapAllocator> m_transformTrackWeights;   // 0x18
    hkArray<unsigned char,hkContainerHeapAllocator> m_floatTrackWeights;   // 0x28
    hkRefPtr<hkaAnimationBinding const > m_binding;   // 0x38
    hkArray<hkaAnimationControlListener *,hkContainerHeapAllocator> m_listeners;   // 0x40
    float m_motionTrackWeight;   // 0x50
};
class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};   // enumerators are not in the PDB facts
    float m_masterWeight;   // 0x58
    float m_playbackSpeed;   // 0x5c
    unsigned int m_overflowCount;   // 0x60
    unsigned int m_underflowCount;   // 0x64
    int m_maxCycles;   // 0x68
    hkVector4f m_easeInCurve;   // 0x70
    hkVector4f m_easeOutCurve;   // 0x80
    float m_easeInvDuration;   // 0x90
    float m_easeT;   // 0x94
    hkaDefaultAnimationControl::EaseStatus m_easeStatus;   // 0x98
    float m_cropStartAmountLocalTime;   // 0x9c
    float m_cropEndAmountLocalTime;   // 0xa0
    hkArray<hkaDefaultAnimationControlListener *,hkContainerHeapAllocator> m_defaultListeners;   // 0xa8
    hkaDefaultAnimationControlMapperData* m_mapper;   // 0xb8
};
class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint {};   // enumerators are not in the PDB facts
    virtual ~hkaAnimationBinding();   // slot 0 (+0x0)
    hkStringPtr m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;   // 0x18
    hkArray<short,hkContainerHeapAllocator> m_transformTrackToBoneIndices;   // 0x20
    hkArray<short,hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;   // 0x30
    hkArray<short,hkContainerHeapAllocator> m_partitionIndices;   // 0x40
    hkEnum<hkaAnimationBinding::BlendHint,signed char> m_blendHint;   // 0x50
};
class hkaAnimationControlListener
{
public:
    virtual ~hkaAnimationControlListener();   // the vptr at 0 (declared only)
};
class hkaDefaultAnimationControlListener
{
public:
    virtual ~hkaDefaultAnimationControlListener();   // the vptr at 0 (declared only)
};
class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    virtual ~hkaDefaultAnimationControlMapperData();   // slot 0 (+0x0)
    const hkaSkeletonMapper* m_mapper;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_srcBoneToTrackIndices;   // 0x18
    hkArray<short,hkContainerHeapAllocator> m_dstBoneToTrackIndices;   // 0x28
    hkArray<short,hkContainerHeapAllocator> m_dstTrackToBoneIndices;   // 0x38
};
class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
    struct PartitionMappingRange;
    struct SimpleMapping;
    enum MappingType {};   // enumerators are not in the PDB facts
    hkRefPtr<hkaSkeleton const > m_skeletonA;   // 0x0
    hkRefPtr<hkaSkeleton const > m_skeletonB;   // 0x8
    hkArray<short,hkContainerHeapAllocator> m_partitionMap;   // 0x10
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_simpleMappingPartitionRanges;   // 0x20
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_chainMappingPartitionRanges;   // 0x30
    hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator> m_simpleMappings;   // 0x40
    hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator> m_chainMappings;   // 0x50
    hkArray<short,hkContainerHeapAllocator> m_unmappedBones;   // 0x60
    hkQsTransformf m_extractedMotionMapping;   // 0x70
    hkBool m_keepUnmappedLocal;   // 0xa0
    hkEnum<hkaSkeletonMapperData::MappingType,int> m_mappingType;   // 0xa4
};
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;   // 0x10
};
class hkbEventPayload : public hkReferencedObject
{
public:
};
template<> class hkQueue<hkbEvent>
{
public:
    void enqueue(hkbEvent const & element);   // callee 0x14164a090
    hkbEvent* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
};
class hkbEventQueue
{
public:
    hkQueue<hkbEvent> m_queue;   // 0x0
};
class hkbContext
{
public:
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
class hkbSharedEventQueue
{
public:
    struct QueueEntry;
    hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator> m_queue;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x10
};
class hkbGeneratorOutputListener : public hkReferencedObject
{
public:
};
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;   // 0x0
    hkbVariableValueSet* m_characterPropertyValues;   // 0x8
    const int* m_variableIdMap;   // 0x10
    const int* m_characterPropertyIdMap;   // 0x18
    hkbVariableInfo* m_variableInfos;   // 0x20
    hkbVariableInfo* m_characterPropertyInfos;   // 0x28
    hkbVariableBounds* m_variableBounds;   // 0x30
    int m_numVariableInfos;   // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;   // 0x40
    bool m_hasEnableChanged;   // 0x44
    unsigned char pad_0045[0xb];
};
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;   // 0x10
    hkStringPtr m_name;   // 0x18
    hkRefPtr<hkReferencedObject> m_internalState;   // 0x20
    unsigned short m_nodeId;   // 0x28
    hkBool m_hasActivateBeenCalled;   // 0x2a
    hkBool m_isModifierEnabled;   // 0x2b
};
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();   // the vptr at 0 (declared only)
};
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
};
class hkbAttachmentManager
{
public:
    hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;   // 0x0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;   // 0x18
};
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class StateInfo;
    class TransitionInfoArray;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4
};
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId);
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
class hkbStateListener : public hkReferencedObject
{
public:
};
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

class hkbEventInfo
{
public:
    int m_flags;
    hkbEventInfo() : m_flags(0) {}
};

static inline hkbEventInfo getEventInfo(hkbBehaviorGraphData* data, int eventId)
{
    if (eventId < data->m_eventInfos.getSize())
        return data->m_eventInfos[eventId];
    return hkbEventInfo();
}

// src: rebuilt from the listing and PDB layouts
void hkbClipGenerator::processAcyclicTriggers(float beginTime, float endTime, hkbEventQueue& eventQueue, const hkbContext& context)
{
    if (m_triggers && m_triggers->m_triggers.getSize() > 0)
    {
        const int numTriggers = m_triggers->m_triggers.getSize();
        hkbBehaviorGraphData* data = context.m_behavior->m_data;
        const bool hasData = data != 0;
        for (int i = 0; i < numTriggers; i++)
        {
            const hkbClipTrigger& trigger = m_triggers->m_triggers[i];
            const int eventId = trigger.m_event.m_id;
            if (trigger.m_acyclic && hasData)
            {
                if (!(getEventInfo(data, eventId).m_flags & 1) && !(beginTime > trigger.m_localTime) && trigger.m_localTime < endTime)
                {
                    hkbSymbolIdMap* idMap = context.m_behavior->m_eventIdMap;
                    hkbBehaviorGraph* root = context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph;
                    hkbNode* sender = root->getNodeTemplate(this);
                    hkbEvent event;
                    event.m_id = trigger.m_event.m_id;
                    event.m_payload = trigger.m_event.m_payload;
                    event.m_sender = sender;
                    if (idMap)
                        event.m_id = idMap->getExternal(event.m_id);
                    eventQueue.m_queue.enqueue(event);
                }
            }
        }
    }
}
}   // namespace ns_hkbClipGenerator_processAcyclicTriggers

// @f4 0x1418ad040
namespace ns_hkbClipGenerator_processCyclicTriggersNoLoop {
class hkbEventPayload;
class hkbVariableBindingSet;
class hkbGeneratorSyncInfo;
struct hkbNodeInfo;
class hkbGeneratorOutput;
class hkbCharacterSetup;
class hkbVariableInfo;
class hkbBehaviorGraphStringData;
class hkbVariableValueSet;
class hkaAnimationBinding;
class hkaAnimationControlListener;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbEventBase
{
public:
    int getId() const { return m_id; }
    hkbEventBase(int id, hkbEventPayload* payload) : m_id(id), m_payload(payload) {}
    void setId(int id) { m_id = id; }

protected:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
        : hkbEventBase(id, payload), m_sender(sender)
    {
    }

private:
    hkbNode* m_sender;
};

class hkbEventProperty
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

template <class T>
class hkQueue
{
public:
    void enqueue(const T& value);

private:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

class hkbEventQueue : public hkQueue<hkbEvent>
{};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;
};

class hkbEventInfo
{
public:
    enum Flags
    {
        FLAG_SILENT = 1
    };

    hkbEventInfo() : m_flags(0) {}

    hkFlags<Flags, hkUint32> m_flags;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkbEventInfo getEventInfo(int eventId) const
    {
        if (eventId < m_eventInfos.getSize()) {
            return m_eventInfos[eventId];
        }
        return hkbEventInfo();
    }

private:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
    const hkbBehaviorGraphData* getData() const { return m_data.val(); }
    const hkbSymbolIdMap* getEventIdMap() const { return m_eventIdMap; }

private:
    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behavior; }
    __forceinline hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->getBehaviorGraph();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkaAnimationControl : public hkReferencedObject
{
    hkReal m_localTime;
    hkReal m_weight;
    hkArray<hkUint8> m_transformTrackWeights;
    hkArray<hkUint8> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*> m_listeners;
    hkReal m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    hkReal getCropStartAmountLocalTime() const { return m_cropStartAmountLocalTime; }

private:
    char m_playbackAndEaseState[0x44];
    hkReal m_cropStartAmountLocalTime;
};

class hkbClipTrigger
{
public:
    hkReal getTriggerTime(hkReal duration) const
    {
        if (m_acyclic) {
            return m_localTime;
        }

        hkReal time = m_relativeToEndOfClip ? duration + m_localTime : m_localTime;
        if (!(time >= 0.0f)) {
            time = 0.0f;
        }
        if (time > duration) {
            time = duration;
        }
        return time;
    }

    hkReal m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    hkReal getDurationLocalTime() const;

private:
    enum Mode
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG
    };

    void processCyclicTriggersNoLoop(hkReal startTime, hkReal endTime, bool includeEnd,
                                     hkbEventQueue& eventQueue, const hkbContext& context);

    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    hkUint32 m_userPartitionMask;
    hkReal m_cropStartAmountLocalTime;
    hkReal m_cropEndAmountLocalTime;
    hkReal m_startTime;
    hkReal m_playbackSpeed;
    hkReal m_enforcedDuration;
    hkReal m_userControlledTimeFraction;
    hkInt16 m_animationBindingIndex;
    hkEnum<Mode, hkUint8> m_mode;
    hkUint8 m_flags;
    char m_animDatas[0x10];
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

static_assert(sizeof(hkbGenerator) == 0x88, "Generator layout");
static_assert(sizeof(hkbClipTrigger) == 0x20, "Clip trigger stride");
static_assert(sizeof(hkbEvent) == 0x18, "Behavior event layout");

// src: shared decorated symbol
void hkbClipGenerator::processCyclicTriggersNoLoop(hkReal startTime, hkReal endTime, bool includeEnd,
                                                   hkbEventQueue& eventQueue, const hkbContext& context)
{
    if (startTime > endTime) {
        const hkReal previousStart = startTime;
        startTime = endTime;
        endTime = previousStart;
    }

    const hkReal duration = getDurationLocalTime();
    const hkReal cropStart = m_animationControl->getCropStartAmountLocalTime();
    hkReal startInClip = startTime - cropStart;
    hkReal endInClip = endTime - cropStart;

    hkReal timeScale = 1.0f;
    if (m_enforcedDuration > 0.0f) {
        timeScale = m_enforcedDuration / duration;
        startInClip *= timeScale;
        endInClip *= timeScale;
    }

    if (m_triggers) {
        const int triggerCount = m_triggers->m_triggers.getSize();
        const hkbBehaviorGraphData* behaviorData = context.getBehavior()->getData();
        for (int index = 0; index < triggerCount; ++index) {
            const hkbClipTrigger& trigger = m_triggers->m_triggers[index];
            const int eventId = trigger.m_event.m_id;
            if (behaviorData) {
                const hkbEventInfo eventInfo = behaviorData->getEventInfo(eventId);
                if (eventInfo.m_flags.anyIsSet(hkbEventInfo::FLAG_SILENT)) {
                    continue;
                }
            }

            // Converting to the clip timeline and back preserves the original rounding at the endpoints.
            const hkReal triggerTime =
                (trigger.getTriggerTime(duration) * timeScale + m_cropStartAmountLocalTime) - m_cropStartAmountLocalTime;
            if (trigger.m_acyclic || startInClip > triggerTime) {
                continue;
            }
            if ((includeEnd && endInClip >= triggerTime) || (!includeEnd && endInClip > triggerTime)) {
                const hkbSymbolIdMap* eventIdMap = context.getBehavior()->getEventIdMap();
                hkbNode* sender = context.getRootBehavior()->getNodeTemplate(this);
                hkbEvent event(trigger.m_event.m_id, trigger.m_event.m_payload.val(), sender);
                if (eventIdMap) {
                    event.setId(eventIdMap->getExternal(event.getId()));
                }
                eventQueue.enqueue(event);
            }
        }
    }
}
}   // namespace ns_hkbClipGenerator_processCyclicTriggersNoLoop

// @f4 0x1418ad2b0
namespace ns_hkbClipGenerator_computeBeginAndEndLocalTime {
class hkaAnimation;

class hkaAnimationBinding : public hkReferencedObject
{
private:
    unsigned char m_unmodeledSkeletonName[8];

public:
    const hkaAnimation* m_animation;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    virtual void update(float timestep) = 0;
    virtual void getFutureTime(float timestep, float& localTime, int& loopCount) const = 0;

    float getLocalTime() const { return m_localTime; }
    const hkaAnimationBinding* getBinding() const { return m_binding; }

private:
    float m_localTime;
    unsigned char m_unmodeledControlState[0x24];
    const hkaAnimationBinding* m_binding;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    void setPlaybackSpeed(float speed) { m_playbackSpeed = speed; }
    float getPlaybackSpeed() const { return m_playbackSpeed; }
    float getCropStartAmountLocalTime() const { return m_cropStartAmountLocalTime; }

private:
    unsigned char m_unmodeledControllerState[0x1c];
    float m_playbackSpeed;
    unsigned char m_unmodeledLoopState[0x3c];
    float m_cropStartAmountLocalTime;
};

class hkbClipGenerator : public hkReferencedObject
{
public:
    float getDurationLocalTime() const;

private:
    enum PlaybackMode : unsigned char
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG
    };

    enum ClipFlags
    {
        FLAG_CONTINUE_MOTION_AT_END = 1
    };

    float computeSpeed() const;
    void computeFinalFrameTimes(float timestep, unsigned int playingForward, float& beginMotionLocalTime,
                                float& endLocalTime) const;
    void computeBeginAndEndLocalTime(float timestep, float& beginLocalTime, float& beginMotionLocalTime,
                                     float& endLocalTime, int& loopCount, bool& atEnd) const;

    unsigned char m_unmodeledGeneratorState[0x94];
    float m_cropStartAmountLocalTime;
    unsigned char m_unmodeledPlaybackSettings[0x10];
    float m_userControlledTimeFraction;
    unsigned char m_unmodeledAnimationIndex[2];
    PlaybackMode m_mode;
    unsigned char m_flags;
    unsigned char m_unmodeledAnimationState[0x10];
    hkaDefaultAnimationControl* m_control;
    unsigned char m_unmodeledSamplingState[0x68];
    float m_localTime;
    unsigned char m_unmodeledTimeState[4];
    float m_previousUserControlledTimeFraction;
    unsigned char m_unmodeledMotionState[4];
    unsigned char m_atEnd;
};

// src: stock symbol map, 0x1418ad2b0
void hkbClipGenerator::computeBeginAndEndLocalTime(float timestep, float& beginLocalTime, float& beginMotionLocalTime,
                                                   float& endLocalTime, int& loopCount, bool& atEnd) const
{
    atEnd = m_atEnd != 0;
    if (m_mode == MODE_USER_CONTROLLED) {
        const float duration = getDurationLocalTime();
        beginMotionLocalTime = duration * m_previousUserControlledTimeFraction + m_cropStartAmountLocalTime;
        endLocalTime = duration * m_userControlledTimeFraction + m_cropStartAmountLocalTime;
        beginLocalTime = beginMotionLocalTime;
        loopCount = 0;
        return;
    }

    const float localTime = m_localTime;
    beginMotionLocalTime = localTime;
    beginLocalTime = localTime;
    const float speed = computeSpeed();
    m_control->setPlaybackSpeed(speed);

    if (!m_atEnd) {
        const float localTimestep = timestep * m_control->getPlaybackSpeed();
        const hkaAnimationBinding* const binding = m_control->getBinding();
        if (binding && binding->m_animation) {
            m_control->getFutureTime(timestep, endLocalTime, loopCount);
        } else {
            endLocalTime = m_control->getLocalTime();
            loopCount = 0;
        }

        if (m_mode == MODE_SINGLE_PLAY) {
            const float cropStart = m_control->getCropStartAmountLocalTime();
            const float duration = getDurationLocalTime();
            const float predictedTime = beginLocalTime + localTimestep;
            const float cropEnd = duration + cropStart;
            const float timeAfterEnd = predictedTime - cropEnd;
            const float timeBeforeStart = cropStart - predictedTime;
            if (timeAfterEnd >= 0.0f) {
                if ((m_flags & FLAG_CONTINUE_MOTION_AT_END) && timeAfterEnd > 0.0f) {
                    computeFinalFrameTimes(timestep, 1, beginMotionLocalTime, endLocalTime);
                } else {
                    endLocalTime = cropEnd;
                }
                atEnd = true;
                loopCount = 0;
            } else if (timeBeforeStart >= 0.0f) {
                if ((m_flags & FLAG_CONTINUE_MOTION_AT_END) && timeBeforeStart > 0.0f) {
                    computeFinalFrameTimes(timestep, 0, beginMotionLocalTime, endLocalTime);
                } else {
                    endLocalTime = cropStart;
                }
                atEnd = true;
                loopCount = 0;
            }
        } else if (m_mode == MODE_PING_PONG && (loopCount & 1)) {
            const float duration = getDurationLocalTime();
            endLocalTime = 2.0f * m_control->getCropStartAmountLocalTime() + (duration - endLocalTime);
        }
    } else if (m_flags & FLAG_CONTINUE_MOTION_AT_END) {
        computeFinalFrameTimes(timestep, speed > 0.0f, beginMotionLocalTime, endLocalTime);
        beginLocalTime = beginMotionLocalTime;
        loopCount = 0;
    } else {
        beginMotionLocalTime = 0.0f;
        endLocalTime = 0.0f;
        beginLocalTime = 0.0f;
        loopCount = 0;
    }
}
}   // namespace ns_hkbClipGenerator_computeBeginAndEndLocalTime

// @f4 0x1418ad570
namespace ns_hkbClipGenerator_computeFinalFrameTimes {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkBool
{
public:
    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaAnimationControlListener;

class hkVector4f
{
public:
    __m128 m_quad;
};

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    __forceinline float min2(float x, float y) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
}

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;
    float m_weight;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<hkUint8, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};

    float m_masterWeight;
    float m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

struct hkaAnimationSampleOnlyJob
{
    struct AnimationData;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    enum PlaybackMode {};

    float getDurationLocalTime() const;

private:
    void computeFinalFrameTimes(float timestep, hkUint32 lastFrame, float& beginAnimLocalTime, float& endAnimLocalTime) const;

public:
    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    hkUint32 m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    hkInt16 m_animationBindingIndex;
    hkEnum<PlaybackMode, hkInt8> m_mode;
    char m_flags;
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

// The local-time window of the final frame: the clip's end going back by timestep when playing the last frame,
// otherwise its (cropped) start going forward.
// src: PC_PDB_2019 0x1418ad570
void hkbClipGenerator::computeFinalFrameTimes(float timestep, hkUint32 lastFrame, float& beginAnimLocalTime, float& endAnimLocalTime) const
{
    const float startTime = m_animationControl.m_pntr->m_cropStartAmountLocalTime;
    const float endTime = getDurationLocalTime() + startTime;
    if (lastFrame)
    {
        endAnimLocalTime = endTime;
        beginAnimLocalTime = hkMath::max2(endTime - timestep, startTime);
    }
    else
    {
        endAnimLocalTime = startTime;
        beginAnimLocalTime = hkMath::min2(startTime + timestep, endTime);
    }
}
}   // namespace ns_hkbClipGenerator_computeFinalFrameTimes

// @f4 0x1418ad890
namespace ns_hkbClipGenerator_computeSpeed {
extern float real_3f800000;

float hkbClipGenerator_getDurationLocalTime(void* self);

struct ScaleObject
{
    uint8_t unk00[0xb0];
    float scale;
    float divisor;
    uint8_t unkB8[0xbe - 0xb8];
    uint8_t mode;
    uint8_t unkBF[0x152 - 0xbf];
    uint8_t negate;
};

float hkbClipGenerator_computeSpeed(ScaleObject* self)
{
    float ratio = hkbClipGenerator_getDurationLocalTime(self);
    if (ratio > 0.0f && self->divisor > 0.0f)
        ratio /= self->divisor;
    else
        ratio = real_3f800000;

    float result = ratio * self->scale;

    if (self->mode == 3 && self->negate != 0)
        result = -result;

    return result;
}
}   // namespace ns_hkbClipGenerator_computeSpeed

// @f4 0x1418ad8f0
namespace ns_hkbClipGenerator_computeStartTime {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbClipGenerator
{
public:
    float getDurationLocalTime(void) const;
    float computeStartTime(void) const;

    uint8_t unknown000[0xac];
    float unknown0ac;
    uint8_t unknown0b0[0x04];
    float unknown0b4;
};

float hkbClipGenerator::computeStartTime(void) const
{
    float duration = getDurationLocalTime();
    float startTime;
    if (unknown0b4 > 0.0f)
        startTime = unknown0ac / unknown0b4 * duration;
    else
        startTime = unknown0ac;
    if (startTime > duration)
        startTime = duration;
    return startTime;
}
}   // namespace ns_hkbClipGenerator_computeStartTime

// @f4 0x1418ad940
namespace ns_hkbClipGenerator_sortTriggers {
class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty() { m_id = -1; m_payload = 0; }
    __forceinline hkbEventProperty(const hkbEventProperty& e) throw()
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline ~hkbEventProperty() throw() { setPayload(0); }
    __forceinline void setPayload(hkbEventPayload* payload) throw()
    {
        if (payload) payload->addReference();
        if (m_payload) m_payload->removeReference();
        m_payload = payload;
    }
};

class hkbClipTrigger
{
public:
    __forceinline hkbClipTrigger() : m_localTime(0.0f), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false) {}
    hkbClipTrigger& operator=(const hkbClipTrigger& t) throw();
    __forceinline void assign(const hkbClipTrigger& t) throw()
    {
        m_localTime = t.m_localTime;
        m_event.m_id = t.m_event.m_id;
        m_event.setPayload(t.m_event.m_payload);
        m_relativeToEndOfClip = t.m_relativeToEndOfClip;
        m_acyclic = t.m_acyclic;
        m_isAnnotation = t.m_isAnnotation;
    }
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator
{
public:
    float getDurationLocalTime() const throw();

private:
    void sortTriggers();
    char m_pad[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    char m_pad2[0xb4 - 0xa0];
    float m_enforcedDuration;
};

template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  __forceinline hkFixedArray() {}

public:
  __forceinline T *begin() { return m_data; }
  __forceinline T &operator[](int i) { return m_data.val()[i]; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  __forceinline hkLocalBuffer(int n) throw() { this->m_data = hkAllocateStack<T>(n); this->m_size = n; }
  __forceinline ~hkLocalBuffer() throw() { hkDeallocateStack(this->m_data.val(), this->m_size); }
};

// src: PC_PDB_2019 0x1418ad940
void hkbClipGenerator::sortTriggers()
{
    if (m_triggers.val())
    {
        int numTriggers = m_triggers->m_triggers.getSize();
        if (numTriggers > 1)
        {
            float duration = m_enforcedDuration;
            if (!(duration > 0.0f))
                duration = getDurationLocalTime();
            hkLocalBuffer<float> times(numTriggers);
            for (int i = 0; i < numTriggers; i++)
            {
                const hkbClipTrigger& trigger = m_triggers->m_triggers[i];
                float t;
                if (trigger.m_acyclic)
                {
                    t = trigger.m_localTime;
                }
                else
                {
                    if (trigger.m_relativeToEndOfClip)
                        t = duration + trigger.m_localTime;
                    else
                        t = trigger.m_localTime;
                    if (!(t >= 0.0f)) t = 0.0f;
                    if (t > duration) t = duration;
                }
                times[i] = t;
            }
            numTriggers--;
            bool swapped = true;
            for (int pass = 0; pass < numTriggers; pass++)
            {
                if (!swapped)
                    break;
                swapped = false;
                const int last = numTriggers - pass;
                for (int j = 0; j < last; j++)
                {
                    if (!(times[j + 1] >= times[j]))
                    {
                        hkbClipTrigger temp = m_triggers->m_triggers[j];
                        m_triggers->m_triggers[j] = m_triggers->m_triggers[j + 1];
                        m_triggers->m_triggers[j + 1].assign(temp);
                        swapped = true;
                        const float t = times[j];
                        times[j] = times[j + 1];
                        times[j + 1] = t;
                    }
                }
            }
        }
    }
}
}   // namespace ns_hkbClipGenerator_sortTriggers

// @f4 0x1418ae060
namespace ns_hkbClipGenerator_deactivateInternal {
struct Object;

struct Object
{
    uint8_t pad0[0x151];
    unsigned char m151; // +0x151
};


void hkbClipGenerator_deactivateInternal(Object* apArg1)
{
    apArg1->m151 = 0;
}
}   // namespace ns_hkbClipGenerator_deactivateInternal

// @f4 0x1418ae070
namespace ns_hkbClipGenerator_checkAtEnd {
struct ScaleObject;

struct SubObject
{
    uint8_t unk00[0x9c];
    float threshold;
};

struct State
{
    uint8_t unk00[0xd0];
    SubObject* subObject;
    uint8_t unkD8[0x68];
    float bound;
    uint8_t unk144[0xc];
    bool active;
};
float hkbClipGenerator_computeSpeed(ScaleObject*);

void hkbClipGenerator_checkAtEnd(State* state)
{
    if (!state->active)
        return;

    float value = hkbClipGenerator_computeSpeed(reinterpret_cast<ScaleObject*>(state));
    float threshold = state->subObject->threshold;
    if (threshold >= state->bound)
        state->active = !(value > 0.0f);
    else
        state->active = (value >= 0.0f);
}
}   // namespace ns_hkbClipGenerator_checkAtEnd

// @f4 0x1418ae0e0
namespace ns_hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation {
struct Obj
{
    void hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation();
};

void Obj::hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation()
{
}
}   // namespace ns_hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation

// @f4 0x1418ae470
namespace ns_getDefaultAnimation {
extern "C" int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkaAnimationBinding_vftable[];
extern "C" void* (*imp_TlsGetValue)(unsigned long);
extern "C" void* hkbAnimationBindingWithTriggers_ctor(void*);
extern "C" void hkStringPtr_ctor(void*);
extern "C" void hkaAnimationBinding_setIdentity(void*);
extern "C" void* hkaReferencePoseAnimation_ctor_hkaSkeleton(void*, void*, int, int);

struct HkRefObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkRefObj* o = (HkRefObj*)p;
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

void* getDefaultAnimation(void* a1, void* a2)
{
    void* result;
    void* p = *(void**)a1;
    void* q = ((void**)p)[20];
    if (q != 0)
    {
        void* r = ((void**)q)[36];
        if (r != 0)
        {
            result = ((void* (*)(void*, void*, void*))(*(void***)r)[4])(r, a1, a2);
            if (result != 0)
            {
                return result;
            }
        }
    }
    void** heap = (void **)(((void**)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))[11]);
    void* mem = ((void* (*)(void*, unsigned __int64))(*(void***)heap)[1])(heap, 0x30);
    void* binding;
    if (mem != 0)
    {
        binding = hkbAnimationBindingWithTriggers_ctor(mem);
    }
    else
    {
        binding = 0;
    }
    void** heap2 = (void **)(((void**)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))[11]);
    void* str = ((void* (*)(void*, unsigned __int64))(*(void***)heap2)[1])(heap2, 0x58);
    if (str != 0)
    {
        *(unsigned __int32*)((char*)str + 8) = 0xffff0001;
        *(void**)str = (void*)hkaAnimationBinding_vftable;
        hkStringPtr_ctor((char*)str + 0x10);
        ((unsigned __int64*)str)[3] = 0;
        ((unsigned __int64*)str)[4] = 0;
        ((unsigned __int32*)str)[10] = 0;
        ((unsigned __int32*)str)[11] = 0x80000000;
        ((unsigned __int64*)str)[6] = 0;
        ((unsigned __int32*)str)[14] = 0;
        ((unsigned __int32*)str)[15] = 0x80000000;
        ((unsigned __int64*)str)[8] = 0;
        ((unsigned __int32*)str)[18] = 0;
        ((unsigned __int32*)str)[19] = 0x80000000;
        ((unsigned __int8*)str)[0x50] = 0;
    }
    else
    {
        str = 0;
    }
    void* old = ((void**)binding)[2];
    if (old != 0 && old != str)
    {
        HkRemoveReference(old);
    }
    ((void**)binding)[2] = str;
    hkaAnimationBinding_setIdentity(str);
    void** heap3 = (void **)(((void**)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))[11]);
    void* mem3 = ((void* (*)(void*, unsigned __int64))(*(void***)heap3)[1])(heap3, 0x40);
    void* anim = 0;
    if (mem3 != 0)
    {
        void* base = *(void**)a1;
        void* skel = ((void**)((void**)base)[15])[4];
        anim = hkaReferencePoseAnimation_ctor_hkaSkeleton(mem3, skel, -1, -1);
    }
    void* bindObj = ((void**)binding)[2];
    void* old2 = ((void**)bindObj)[3];
    if (old2 != 0 && old2 != anim)
    {
        HkRemoveReference(old2);
    }
    ((void**)bindObj)[3] = anim;
    return binding;
}
}   // namespace ns_getDefaultAnimation

// @f4 0x1418ae6c0
namespace ns_hkArrayUtil_constructWithArray_hkbClipTrigger {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value - 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                vfn2();
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbEventPayload : public hkReferencedObject
{
};

struct hkbEventBase
{
    int m_id;
    uint8_t pad4[0x4];
    hkbEventPayload* m_payload;

    __declspec(nothrow) hkbEventBase() : m_id(0), m_payload(nullptr) {}

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

class hkbEventProperty : public hkbEventBase
{
public:
    __declspec(nothrow) hkbEventProperty() : hkbEventBase() {}

    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other)
    {
    }
};

typedef signed char hkBool;

struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

template <>
void hkArrayUtil::constructWithArray<hkbClipTrigger>(
    hkbClipTrigger* t, int n, const hkbClipTrigger* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbClipTrigger(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkbClipTrigger

// @f4 0x1418ae8e0
namespace ns_hkArrayUtil_destruct_hkbClipTrigger {
// src: PC_PDB_2019 0x1418ae8e0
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

class ClipTrigger
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pData;
	char m_pad1[8];

	~ClipTrigger()
	{
		if (m_pData != 0)
			m_pData->removeReference();
		m_pData = 0;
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

// src: PC_PDB_2019 0x1418ae8e0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<ClipTrigger>(ClipTrigger* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbClipTrigger

// @f4 0x1418aebf0
namespace ns_hkbClipTrigger_ctor_hkbClipGenerator {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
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

void* hkbClipTrigger_ctor_hkbClipGenerator(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    int value = apArg2->m8;
    apArg1->m10 = 0;
    apArg1->m8 = value;
    void* value3 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value2 = apArg2->m10;
        HkAddReference(apArg2->m10);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    apArg1->m18 = apArg2->m18;
    apArg1->m19 = apArg2->m19;
    apArg1->m1a = apArg2->m1a;
    return apArg1;
}
}   // namespace ns_hkbClipTrigger_ctor_hkbClipGenerator

// @f4 0x1418aecc0
namespace ns_hkbClipTrigger_ctor_float {
struct Object;
struct Object2;

struct Object
{
    float m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    void* m10;
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

Object* hkbClipTrigger_ctor_float(Object* apArg1, float apArg2, Object2* apArg3, unsigned char apArg4, unsigned char apArg5, unsigned char apArg6)
{
    apArg1->m0 = apArg2;
    int value = apArg3->m0;
    apArg1->m10 = 0;
    apArg1->m8 = value;
    void* value3 = apArg3->m8;
    if (apArg3->m8 != 0)
    {
        void* value2 = apArg3->m8;
        HkAddReference(apArg3->m8);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    (&apArg1->m18)[0] = apArg4;
    apArg1->m19 = apArg5;
    apArg1->m1a = apArg6;
    return apArg1;
}
}   // namespace ns_hkbClipTrigger_ctor_float

// @f4 0x1418aee00
namespace ns_hkArray_dtor_hkaAnimationSampleOnlyJob {
// src: PC_PDB_2019 0x1418aee00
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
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

// src: PC_PDB_2019 0x1418aee00
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	char m_pad[240];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1418aee00
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkaAnimationSampleOnlyJob

// @f4 0x1418aee70
namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418aee70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_dtor

// @f4 0x1418aeed0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_dtor {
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

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEventBase { public: int m_id; int m_pad04; hkRefPtr<hkbEventPayload> m_payload; };
class hkbEventProperty : public hkbEventBase {};
class hkbClipTrigger {
public:
    float m_localTime;            // 00
    int m_pad04;
    hkbEventProperty m_event;     // 08 (payload 10)
    bool m_relativeToEndOfClip;   // 18
    bool m_acyclic;
    bool m_isAnnotation;
};

// src: PC_PDB_2019 0x1418aeed0
template <>
hkArray<hkbClipTrigger, hkContainerHeapAllocator>::~hkArray() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_dtor

// @f4 0x1418aefd0
namespace ns_hkRefPtr_hkaDefaultAnimationControl_dtor {
// src: reasoned - Havok-style reference counted object (count in the low half of +8,
// memory size in the high half; size 0 = not heap owned, never released).
class hkReferencedObject
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void deleteThisReferencedObject();  // 18

	union
	{
		uint32_t memSizeAndRefCount;  // 08
		struct
		{
			uint16_t referenceCount;  // 08
			uint16_t memSize;         // 0A
		};
	};

	void removeReference()
	{
		if (memSize != 0) {
			uint32_t oldValue;
			uint32_t newValue;
			do {
				oldValue = memSizeAndRefCount;
				newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
			} while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
	~hkRefPtr();
	T* m_pntr;
};

// src: PC_PDB_2019 0x1418aefd0
template <>
hkRefPtr<hkaDefaultAnimationControl>::~hkRefPtr()
{
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hkaDefaultAnimationControl_dtor

// @f4 0x1418af030
namespace ns_hkRefPtr_hkbClipTriggerArray_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbClipTriggerArray_dtor

// @f4 0x1418af370
namespace ns_hkbClipTrigger_dtor {
// src: PC_PDB_2019 0x1418af370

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

struct hkbClipTrigger {
    uint8_t unk00[0x10];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbClipTrigger_dtor

// @f4 0x1418af4c0
namespace ns_hkaAnimationBinding_operator_new {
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

void hkaAnimationBinding_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkaAnimationBinding_operator_new

// @f4 0x1418af4f0
namespace ns_hkaDefaultAnimationControlMapperData_operator_new {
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

void hkaDefaultAnimationControlMapperData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkaDefaultAnimationControlMapperData_operator_new

// @f4 0x1418af520
namespace ns_hkaReferencePoseAnimation_operator_new_hkbClipGenerator {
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

void hkaReferencePoseAnimation_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkaReferencePoseAnimation_operator_new_hkbClipGenerator

// @f4 0x1418af550
namespace ns_hkbClipGenerator_operator_new {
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

void hkbClipGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbClipGenerator_operator_new

// @f4 0x1418af580
namespace ns_hkbClipTriggerArray_operator_new_hkbClipGenerator {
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

void hkbClipTriggerArray_operator_new_hkbClipGenerator(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbClipTriggerArray_operator_new_hkbClipGenerator

// @f4 0x1418af5b0
namespace ns_hkaAnimationSampleOnlyJob_AnimationData_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* context;
};

struct Dispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void dispatch(void* object, uint32_t size);
};

void hkaAnimationSampleOnlyJob_AnimationData_operator_delete(void* object)
{
    if (object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* threadContext = (ThreadContext*)tls;
        Dispatcher* dispatcher = (Dispatcher*)threadContext->context;
        dispatcher->dispatch(object, 0xf0);
    }
}
}   // namespace ns_hkaAnimationSampleOnlyJob_AnimationData_operator_delete

// @f4 0x1418af5f0
namespace ns_hkaAnimationBinding_operator_delete {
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

void hkaAnimationBinding_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaAnimationBinding_operator_delete

// @f4 0x1418af640
namespace ns_hkbClipGenerator_operator_delete {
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

void hkbClipGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbClipGenerator_operator_delete

// @f4 0x1418af690
namespace ns_hkbClipTrigger_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbClipTrigger_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbClipTrigger_operator_delete

// @f4 0x1418af6d0
namespace ns_hkbClipTriggerArray_operator_delete {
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

void hkbClipTriggerArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbClipTriggerArray_operator_delete

// @f4 0x1418af930
namespace ns_hkRefPtr_hkaDefaultAnimationControl_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418af930
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkaDefaultAnimationControl_operator_assign

// @f4 0x1418af9c0
namespace ns_hkRefPtr_hkbClipTriggerArray_operator_assign_hkbClipGenerator {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418af9c0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbClipTriggerArray_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbClipTriggerArray_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbClipTriggerArray_operator_assign_hkbClipGenerator

// @f4 0x1418afa60
namespace ns_hkRefPtr_hkbClipTriggerArray_operator_assign_hkbClipGenerator_2 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418afa60
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbClipTriggerArray_operator_assign_hkbClipGenerator_2

// @f4 0x1418afaf0
namespace ns_hkbClipTrigger_operator_assign {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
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

void* hkbClipTrigger_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    void* value3 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value2 = apArg2->m10;
        HkAddReference(apArg2->m10);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    apArg1->m18 = apArg2->m18;
    apArg1->m19 = apArg2->m19;
    apArg1->m1a = apArg2->m1a;
    return apArg1;
}
}   // namespace ns_hkbClipTrigger_operator_assign

// @f4 0x1418afc40
namespace ns_hkaAnimationSampleOnlyJob_AnimationData_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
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
    void* allocator;
};

struct AllocatorInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* pointer, uint32_t size);
};

void* hkaAnimationSampleOnlyJob_AnimationData_scalar_deleting_dtor(void* pointer, uint8_t flags)
{
    if ((flags & 1) != 0 && pointer != 0) {
        void* threadData = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* data = (ThreadData*)threadData;
        AllocatorInterface* allocator = (AllocatorInterface*)data->allocator;
        allocator->unk10(pointer, 0xf0);
    }
    return pointer;
}
}   // namespace ns_hkaAnimationSampleOnlyJob_AnimationData_scalar_deleting_dtor

// @f4 0x1418afc80
namespace ns_hkaAnimationBinding_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

class hkaAnimation;

// Binds an animation's tracks to a skeleton's bones.  src: PC_PDB_2019
class hkaAnimationBinding : public hkReferencedObject {
public:
    hkaAnimationBinding() {}
    virtual ~hkaAnimationBinding();

    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hkaAnimationBinding* object = static_cast<hkaAnimationBinding*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hkaAnimationBinding) : object->m_memSize);
    }

    const char* m_originalSkeletonName;
    hkaAnimation* m_animation;
    char m_transformTrackToBoneIndices[16];
    char m_floatTrackToFloatSlotIndices[16];
    char m_partitionIndices[16];
    signed char m_blendHint;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x1418afc80
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hkaAnimationBinding>(void*);
}   // namespace ns_hkaAnimationBinding_scalar_deleting_dtor

// @f4 0x1418afce0
namespace ns_hkbClipGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbClipGenerator_dtor(void* self);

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
    hkbClipGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x160 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbClipGenerator_scalar_deleting_dtor

// @f4 0x1418afd40
namespace ns_hkbClipTrigger_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadLocal
{
    uint8_t unk00[0x58];
    void* allocator;
};

struct Allocator
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* memory, uint32_t size) = 0;
};

struct RefObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;

    union
    {
        uint32_t combined;
        struct
        {
            uint16_t low;
            uint16_t high;
        } halves;
    } counts;
};

struct Owner
{
    uint8_t unk00[0x10];
    RefObject* object;
};

uintptr_t hkbClipTrigger_scalar_deleting_dtor(uintptr_t ownerAddr, uint32_t flags)
{
    Owner* owner = (Owner*)ownerAddr;
    RefObject* object = owner->object;
    if (object != 0 && object->counts.halves.high != 0)
    {
        uint32_t oldCount;
        uint32_t newCount;
        do
        {
            oldCount = object->counts.combined;
            newCount = (oldCount & 0xFFFF0000u) | ((oldCount - 1) & 0xFFFFu);
        } while (_InterlockedCompareExchange((long*)&object->counts.combined, (long)newCount, (long)oldCount) != (long)oldCount);

        if ((uint16_t)newCount == 0)
            object->unk18();
    }

    owner->object = 0;

    if ((flags & 1) != 0 && ownerAddr > 0)
    {
        ThreadLocal* tls = (ThreadLocal*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = (Allocator*)tls->allocator;
        allocator->unk10((void*)ownerAddr, 0x20);
    }

    return ownerAddr;
}
}   // namespace ns_hkbClipTrigger_scalar_deleting_dtor

// @f4 0x1418afde0
namespace ns_hkbClipTriggerArray_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkbClipTriggerArray_dtor(hkReferencedObject* self);

void* hkbClipTriggerArray_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbClipTriggerArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbClipTriggerArray_scalar_deleting_dtor

// @f4 0x1418aff40
namespace ns_hkArrayBase_hkaAnimationSampleOnlyJob_AnimationData_clearAndDeallocate {
struct hkArrayBase_hkaAnimationSampleOnlyJob_AnimationData_clearAndDeallocate_Struct
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_hkaAnimationSampleOnlyJob_AnimationData_clearAndDeallocate(hkArrayBase_hkaAnimationSampleOnlyJob_AnimationData_clearAndDeallocate_Struct* self, void* param_rdx)
{
    uint32_t flags = self->unk0c;
    void* obj = param_rdx;
    self->unk08 = 0;
    if ((int32_t)flags >= 0)
    {
        void** vtable = *reinterpret_cast<void***>(obj);
        void* data = self->unk00;
        uint32_t count = flags & 0x3fffffffU;
        uint32_t size = count * 0xf0U;
        typedef void (*FUN_VTABLE_FUNC)(void*, void*, uint32_t);
        FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[4]);
        func(obj, data, size);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
}
}   // namespace ns_hkArrayBase_hkaAnimationSampleOnlyJob_AnimationData_clearAndDeallocate

// @f4 0x1418affa0
namespace ns_hkArrayBase_hkbClipGenerator_Echo_clearAndDeallocate {
class PooledBlockHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Free(void* block, uint32_t bytes);
};

// Sixteen-byte elements; the top bit of capacity marks a block the array does not own.
struct PooledPairArray {
    void* data;
    uint32_t size;
    int32_t capacity;
};

// src: reasoned name (empties the array and returns its block to the heap it came from)
void hkArrayBase_hkbClipGenerator_Echo_clearAndDeallocate(PooledPairArray* array, PooledBlockHeap* heap)
{
    array->size = 0;
    if (array->capacity >= 0) {
        heap->Free(array->data, (array->capacity & 0x3fffffff) * 16);
    }
    array->data = nullptr;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbClipGenerator_Echo_clearAndDeallocate

// @f4 0x1418b0000
namespace ns_hkArrayBase_hkbClipTrigger_clearAndDeallocate {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkbClipTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad18[0x8];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbClipTrigger>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkbClipTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbClipTrigger();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbClipTrigger)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_clearAndDeallocate

// @f4 0x1418b00e0
namespace ns_hkArrayBase_hkbClipTrigger_pushBack {
extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int size);

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

struct hkbEventBase
{
    int m_id;
    uint8_t pad4[0x4];
    hkbEventPayload* m_payload;

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

struct hkbEventProperty : public hkbEventBase
{
    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other)
    {
    }
};

struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    signed char m_relativeToEndOfClip;
    signed char m_acyclic;
    signed char m_isAnnotation;

    __forceinline __declspec(nothrow) hkbClipTrigger(const hkbClipTrigger& other)
        : m_localTime(other.m_localTime),
          m_event(other.m_event),
          m_relativeToEndOfClip(other.m_relativeToEndOfClip),
          m_acyclic(other.m_acyclic),
          m_isAnnotation(other.m_isAnnotation)
    {
    }
};

class ArrayBase
{
public:
    void hkArrayBase_hkbClipTrigger_pushBack(hkMemoryAllocator& alloc, const hkbClipTrigger& t);

private:
    hkbClipTrigger* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void ArrayBase::hkArrayBase_hkbClipTrigger_pushBack(hkMemoryAllocator& alloc, const hkbClipTrigger& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hkbClipTrigger));
    }
    hkbClipTrigger* const dst = m_data + m_size;
    if (dst)
    {
        new (dst) hkbClipTrigger(t);
    }
    ++m_size;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_pushBack

// @f4 0x1418b01f0
namespace ns_hkArrayBase_hkbClipGenerator_Echo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbClipGenerator_Echo_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbClipGenerator_Echo_reserve

// @f4 0x1418b0240
namespace ns_hkArrayBase_hkbClipTrigger_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbClipTrigger_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_reserve

// @f4 0x1418b0290
namespace ns_hkArrayBase_hkbClipGenerator_Echo_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkbClipGenerator_Echo_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkbClipGenerator_Echo_setSize

// @f4 0x1418b0440
namespace ns_hkArrayBase_hkbClipTrigger_clear {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkbClipTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad18[0x8];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbClipTrigger>::clear()
{
    hkbClipTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbClipTrigger();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_clear

// @f4 0x1418b04f0
namespace ns_hkArray_clearAndDeallocate_hkaAnimationSampleOnlyJob {
struct Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xf0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hkaAnimationSampleOnlyJob

// @f4 0x1418b0560
namespace ns_hkArray_clearAndDeallocate_hkbClipGenerator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkbClipGenerator(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbClipGenerator

// @f4 0x1418b05c0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_clearAndDeallocate {
// Havok base class: one virtual destructor plus the dummy entry that pins the vtable layout.  // src: reasoned
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// The packed size and reference count of a reference-counted object.  // src: PDB 1.10.155
union hkMemSizeAndRefCount
{
    unsigned int m_packed;  // +0x00

    struct hkMemSizeAndRefCountParts
    {
        unsigned short m_referenceCount;  // +0x00
        unsigned short m_memSize;         // +0x02
    } m_parts;
};

// Reference-counted Havok object; the high 16 bits hold the allocation size, the low 16 bits the count.  // src: PDB 1.10.155
class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const { return nullptr; }
    virtual void deleteThisReferencedObject() {}

    void removeReference();

    hkMemSizeAndRefCount m_memSizeAndRefCount;  // +0x08
};

inline void hkReferencedObject::removeReference()
{
    if (m_memSizeAndRefCount.m_parts.m_memSize == 0)
        return;

    unsigned int previous;
    unsigned int updated;
    do
    {
        previous = m_memSizeAndRefCount.m_packed;
        updated = previous ^ ((previous ^ (previous - 1)) & 0xFFFF);
    } while (_InterlockedCompareExchange((long*)&m_memSizeAndRefCount.m_packed, updated, previous) != previous);

    if ((unsigned short)updated == 0)
        deleteThisReferencedObject();
}

// Payload of a behavior event, e.g. a clip trigger.  // src: PDB 1.10.155
class hkbEventPayload : public hkReferencedObject
{
};

// Event id plus its release-counted payload.  // src: PDB 1.10.155
struct hkbEventBase
{
    int m_id;                    // +0x00
    hkbEventPayload* m_payload;  // +0x08

    ~hkbEventBase()
    {
        if (m_payload != nullptr)
            m_payload->removeReference();
        m_payload = nullptr;
    }
};

struct hkbEventProperty : hkbEventBase
{
};

struct hkBool
{
    char m_bool;
};

// One time-stamped event of a clip generator.  // src: PDB 1.10.155
struct hkbClipTrigger
{
    float m_localTime;             // +0x00
    hkbEventProperty m_event;      // +0x08
    hkBool m_relativeToEndOfClip;  // +0x18
    hkBool m_acyclic;              // +0x19
    hkBool m_isAnnotation;         // +0x1A
};

// The heap allocator the Havok containers use: an object whose first word is its vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
    void* m_vtable;  // +0x00
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;  // s_alloc

typedef void (*hkBufFreeFn)(hkContainerHeapAllocator* allocator, void* p, int numBytes);

// Growable array header shared by all Havok arrays.  // src: PDB 1.10.155
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;               // +0x00
    int m_size;              // +0x08
    int m_capacityAndFlags;  // +0x0C

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

// Drops every element and releases the storage.  // src: PDB 1.10.155
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    int count = this->m_size;
    T* data = this->m_data;
    for (__int64 i = count - 1; i >= 0; --i)
        data[i].~T();

    this->m_size = 0;
    if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
    {
        hkBufFreeFn bufFree = (hkBufFreeFn)((const void**)hkContainerHeapAllocator_s_alloc.m_vtable)[4];
        bufFree(&hkContainerHeapAllocator_s_alloc, this->m_data, this->getCapacity() * (int)sizeof(T));
    }
    this->m_data = nullptr;
    this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
}

template class hkArray<hkbClipTrigger, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418b09d0
namespace ns_hkbClipGenerator_getEndOfClipLocalTime {
float hkbClipGenerator_getDurationLocalTime(void* object);

struct Data {
    char unk00[0x9c];
    float bonus;  // 9c
};

struct Object {
    char unk00[0xd0];
    Data* data;  // d0
};

// src: reasoned; hkbClipGenerator_getDurationLocalTime's value plus the data +0x9c bonus. Name unknown.
float hkbClipGenerator_getEndOfClipLocalTime(Object* object)
{
    return hkbClipGenerator_getDurationLocalTime(object) + object->data->bonus;
}
}   // namespace ns_hkbClipGenerator_getEndOfClipLocalTime

// @f4 0x1418b0ad0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* self, void* src, uint32_t count);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    int32_t size;
    uint32_t capacity;
};

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
    uint16_t unk0c;
};

extern "C" void hkArray_hkbClipTrigger_hkContainerHeapAllocator_pushBack(Cls* self, Src* src)
{
    uint32_t cap = self->capacity & 0x3fffffff;
    if (self->size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x20);
    }
    uint8_t* slot = reinterpret_cast<uint8_t*>(self->data) + (static_cast<int64_t>(self->size) << 5);
    if (slot != nullptr) {
        *reinterpret_cast<uint32_t*>(slot) = src->unk00;
        *reinterpret_cast<uint32_t*>(slot + 8) = src->unk08;
        *reinterpret_cast<void**>(slot + 0x10) = nullptr;
        void* rsi = src->unk10;
        if (rsi != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rsi) + 0xa) != 0) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(rsi);
            long old;
            do {
                old = rc->refCount;
                long next = old + 1;
                long delta = (next ^ old) & 0xffff;
                long desired = old ^ delta;
                if (_InterlockedCompareExchange(&rc->refCount, desired, old) == old) break;
            } while (true);
        }
        void* rdx = *reinterpret_cast<void**>(slot + 0x10);
        if (rdx != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rdx) + 0xa) != 0) {
            RefCounted* rc2 = reinterpret_cast<RefCounted*>(rdx);
            long old2;
            long result;
            do {
                old2 = rc2->refCount;
                long next = old2 - 1;
                long delta = (next ^ old2) & 0xffff;
                result = old2 ^ delta;
                if (_InterlockedCompareExchange(&rc2->refCount, result, old2) == old2) break;
            } while (true);
            if ((result & 0xffff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rdx);
                reinterpret_cast<void(*)(void*)>(vtbl[3])(rdx);
            }
        }
        *reinterpret_cast<void**>(slot + 0x10) = rsi;
        *reinterpret_cast<uint8_t*>(slot + 0x18) = src->unk18;
        *reinterpret_cast<uint8_t*>(slot + 0x19) = src->unk19;
        *reinterpret_cast<uint8_t*>(slot + 0x1a) = src->unk1a;
    }
    self->size++;
}
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_pushBack

// @f4 0x1418b0c30
namespace ns_hkRefPtr_hkaAnimation_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkaAnimation_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaAnimation_setAndDontIncrementRefCount

// @f4 0x1418b0ca0
namespace ns_hkRefPtr_hkaAnimationBinding_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkaAnimationBinding_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaAnimationBinding_setAndDontIncrementRefCount

// @f4 0x1418b0d10
namespace ns_hkRefPtr_hkaDefaultAnimationControl_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkaDefaultAnimationControl_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaDefaultAnimationControl_setAndDontIncrementRefCount

// @f4 0x1418b0d80
namespace ns_hkRefPtr_hkbClipTriggerArray_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbClipTriggerArray_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbClipTriggerArray_setAndDontIncrementRefCount

// @f4 0x1418b0e60
namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_setSize

// @f4 0x1418b0ec0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize {
// A game-side payload object; its reference-counting behaviour comes from the shared Havok base.
struct hkbEventPayload : hkReferencedObject
{
};

struct hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;

    hkbEventBase()
      : m_id(-1), m_payload(nullptr)
    {
    }
};

struct hkbEventProperty : hkbEventBase
{
};

// src: PDB 1.10.155
struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    bool m_relativeToEndOfClip;
    bool m_acyclic;
    bool m_isAnnotation;

    hkbClipTrigger()
      : m_localTime(0.0f), m_event(), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false)
    {
    }
};

// The clip-trigger array; its kept copy of the header's force-inlined setSize is 0x1418b0ec0.
struct hkbClipTriggerArray : hkArray<hkbClipTrigger, hkContainerHeapAllocator>
{
    void hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize(int size);
};

// src: PC_PDB_2019 0x1418b0ec0 (hkArray<hkbClipTrigger, hkContainerHeapAllocator>::setSize; sibling 0x1418b02f0)
void hkbClipTriggerArray::hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize(int size)
{
    setSize(size);
}
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize
