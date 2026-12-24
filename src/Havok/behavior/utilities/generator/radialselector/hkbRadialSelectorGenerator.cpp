// Functions of Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141f53110
namespace ns_hkbRadialSelectorGenerator_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
    int m90; // +0x90
    unsigned int m94; // +0x94
    void* m98; // +0x98
    __int64 ma0; // +0xa0
    int ma8; // +0xa8
    unsigned char mac; // +0xac
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbRadialSelectorGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbRadialSelectorGenerator_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0xe);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&apArg1->m50);
    (&apArg1->m78)[0] = 0;
    apArg1->m0 = hkbRadialSelectorGenerator_vftable;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m94 = 0x80000000;
    apArg1->m98 = 0;
    apArg1->ma0 = -1;
    apArg1->ma8 = 0;
    (&apArg1->mac)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbRadialSelectorGenerator_ctor_void

// @f4 0x141f534e0
namespace ns_hkbRadialSelectorGenerator_activate {
struct Object;

struct Object
{
    uint8_t pad0[0xac];
    unsigned char mac; // +0xac
};

void hkbRadialSelectorGenerator_chooseBestPair(Object*);

void hkbRadialSelectorGenerator_activate(Object* apArg1)
{
    apArg1->mac = 0;
    hkbRadialSelectorGenerator_chooseBestPair(apArg1);
}
}   // namespace ns_hkbRadialSelectorGenerator_activate

// @f4 0x141f53500
namespace ns_hkbRadialSelectorGenerator_getMaxNumChildren {
int hkbRadialSelectorGenerator_getMaxNumChildren(int64_t argument1,uint64_t argument2)
{
  int value1;
  int64_t *value2;
  int64_t value3;

  value1 = 0;
  if ((argument2 & 1) != 0) {
    return (*(int *)(argument1 + 0xa4) == -1) + 1;
  }
  value3 = (int64_t)*(int *)(argument1 + 0x90);
  if (0 < value3) {
    value2 = *(int64_t **)(argument1 + 0x88);
    do {
      if (*value2 != 0) {
        value1 = value1 + 1;
      }
      if (value2[2] != 0) {
        value1 = value1 + 1;
      }
      value2 = value2 + 5;
      value3 = value3 + -1;
    } while (value3 != 0);
  }
  return value1;
}
}   // namespace ns_hkbRadialSelectorGenerator_getMaxNumChildren

// @f4 0x141f53550
namespace ns_hkbRadialSelectorGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node, *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false),
        m_syncToParent(false), m_stopped(false) {}
};

class hkbNode {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  virtual void getChildren(int, ChildrenInfo &);
};
class hkbGenerator : public hkbNode {
  char generatorState[128];
};
class hkbRadialSelectorGenerator : public hkbGenerator {
  struct GeneratorInfo {
    hkbGenerator *m_generator;
    float m_angle, m_radialSpeed;
  };
  struct GeneratorPair {
    GeneratorInfo m_generators[2];
    float m_minAngle, m_maxAngle;
  };
  hkArray<GeneratorPair> m_generatorPairs;
  float m_angle, m_radius;
  int m_currentGeneratorPairIndex, m_currentEndpointIndex;

public:
  virtual void getChildren(int flags, hkbNode::ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f53550
void hkbRadialSelectorGenerator::getChildren(
    int flags, hkbNode::ChildrenInfo &childrenInfo) {
  if (flags & 1) {
    if (m_currentGeneratorPairIndex < 0 ||
        m_currentGeneratorPairIndex >= m_generatorPairs.getSize() ||
        m_generatorPairs.getSize() <= 0)
      return;
    if (m_currentEndpointIndex == -1) {
      int count = 0;
      for (int i = 0; i < 2; ++i) {
        if (m_generatorPairs[m_currentGeneratorPairIndex]
                .m_generators[i]
                .m_generator) {
          childrenInfo.m_childInfos.setSize(count + 1);
          childrenInfo.m_childInfos[count++].m_node =
              m_generatorPairs[m_currentGeneratorPairIndex]
                  .m_generators[i]
                  .m_generator;
        }
      }
    } else if (m_generatorPairs[m_currentGeneratorPairIndex]
                   .m_generators[m_currentEndpointIndex]
                   .m_generator) {
      childrenInfo.m_childInfos.setSize(1);
      childrenInfo.m_childInfos[0].m_node =
          m_generatorPairs[m_currentGeneratorPairIndex]
              .m_generators[m_currentEndpointIndex]
              .m_generator;
    }
  } else {
    int count = 0;
    for (int i = 0; i < m_generatorPairs.getSize(); ++i) {
      for (int j = 0; j < 2; ++j) {
        if (m_generatorPairs[i].m_generators[j].m_generator) {
          childrenInfo.m_childInfos.setSize(count + 1);
          childrenInfo.m_childInfos[count++].m_node =
              m_generatorPairs[i].m_generators[j].m_generator;
        }
      }
    }
  }
}
}   // namespace ns_hkbRadialSelectorGenerator_getChildren

// @f4 0x141f53900
namespace ns_hkbRadialSelectorGenerator_isValid {
extern const char string_2347[];   // error string for a null generator
class hkStringPtr {
public:
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};
class hkbCharacter;
class hkbGenerator {
public:
    virtual ~hkbGenerator();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};
template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbRadialSelectorGenerator : public hkbGenerator {
public:
    struct GeneratorPair {
        hkbGenerator* m_generators[2];
        float m_minAngle, m_maxAngle;
        uint64_t unk18, unk20;
    };
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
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
    hkArrayBase<GeneratorPair> m_generatorPairs;   // 88
};

// src: PC_PDB_2019 0x141f53900
bool hkbRadialSelectorGenerator::isValid(const hkbCharacter*, hkStringPtr& errorString) const {
    if (m_generatorPairs.getSize() == 0) {
        errorString = "You must have at least one generator pair.";
        return false;
    }
    for (int i = 0; i < m_generatorPairs.getSize(); i++) {
        if (m_generatorPairs[i].m_generators[0] == 0) {
            errorString = string_2347;
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkbRadialSelectorGenerator_isValid

// @f4 0x141f53970
namespace ns_hkbRadialSelectorGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbRadialSelectorGenerator_ctor_hkbRadialSelectorGenerator(uint64_t, uint64_t);

void hkbRadialSelectorGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb8));
  if (value1 == 0) {
    return;
  }
  hkbRadialSelectorGenerator_ctor_hkbRadialSelectorGenerator((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbRadialSelectorGenerator_cloneNode

// @f4 0x141f539c0
namespace ns_hkbRadialSelectorGenerator_generate {
class hkaSkeleton;
class hkbGeneratorOutput;

class hkbCharacterSetup { public: char pad[0x20]; hkaSkeleton* m_animationSkeleton; };
class hkbCharacter { public: char pad[0x78]; hkbCharacterSetup* m_setup; };
class hkbContext { public: hkbCharacter* m_character; };

struct hkbGeneratorOutputUtils
{
    static void copyGeneratorOutput(const hkbGeneratorOutput& source, hkbGeneratorOutput& destination);
    static void blendOutputs(const hkaSkeleton* skeleton, const hkbGeneratorOutput& a, const hkbGeneratorOutput& b, float weight, hkbGeneratorOutput& output);
};

class hkbGenerator
{
public:
    virtual ~hkbGenerator();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22();
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const = 0;
    char pad[0x88 - 8];
};

class hkbRadialSelectorGenerator : public hkbGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;

    char m_generatorPairs[0x98 - 0x88];
    float m_angle;                      // 0x98
    float m_radius;                     // 0x9c
    int m_currentGeneratorPairIndex;    // 0xa0
    int m_currentEndpointIndex;         // 0xa4
    float m_currentFraction;            // 0xa8
};

// src: PC_PDB_2019 0x141f539c0
void hkbRadialSelectorGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const
{
    if (m_currentEndpointIndex == -1)
    {
        hkbGeneratorOutputUtils::blendOutputs(context.m_character->m_setup->m_animationSkeleton, *activeChildrenOutput[0], *activeChildrenOutput[1], m_currentFraction, output);
    }
    else if (&output != activeChildrenOutput[0])
    {
        hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
    }
}
}   // namespace ns_hkbRadialSelectorGenerator_generate

// @f4 0x141f53a10
namespace ns_hkbRadialSelectorGenerator_canRecycleOutput {
struct Object;

struct Object
{
    uint8_t pad0[0xa4];
    int ma4; // +0xa4
};


bool hkbRadialSelectorGenerator_canRecycleOutput(Object* apArg1)
{
    return (apArg1->ma4 != -1);
}
}   // namespace ns_hkbRadialSelectorGenerator_canRecycleOutput

// @f4 0x141f53a30
namespace ns_hkbRadialSelectorGenerator_updateSync {
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
class hkbGenerator;
class hkbEventPayload;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};

template <typename T>
class hkQueue {
public:
  hkQueue() throw();
  ~hkQueue() throw();
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbGeneratorSyncInfo {
public:
  hkbGeneratorSyncInfo() throw();
  static void *operator new(size_t n) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  char m_syncPoints[0x80];
  float m_duration, m_localTime, m_playbackSpeed;
  hkInt8 m_numSyncPoints;
  hkBool m_isCyclic, m_isMirrored, m_isAdditive;
  char m_syncPointsOfInterval[0x10];
  float m_fraction;
  float m_nativePlaybackSpeed;
};

class hkbCharacter {
public:
  char state[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbNode {
public:
  virtual void vslot();
  char m_pad0[0x78 - 8];
};
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad1[8];
  __forceinline hkbGeneratorSyncInfo &accessSyncInfo() throw() {
    if (!m_syncInfo)
      m_syncInfo = new hkbGeneratorSyncInfo();
    return *m_syncInfo;
  }
};

class hkbBehaviorGraph {
public:
  hkbNode *getNodeClone(hkbNode *nodeTemplate) const throw();
  void setActiveGeneratorLocalTime(const hkbContext &context, hkbGenerator *generatorTemplate, float localTime) throw();
};

class hkbSyncUtils {
public:
  static void computePlaybackSpeeds(hkbGeneratorSyncInfo **activeSyncInfos, float *activeBlendWeights,
                                    int numActiveSyncInfos, hkbGeneratorSyncInfo **newSyncInfos,
                                    float *newBlendWeights, int numNewSyncInfos,
                                    hkbGeneratorSyncInfo *parentSyncInfo) throw();
};
extern void hkString_memCpy(void *dst, const void *src, int n) throw();
extern bool ENABLE_FAST_FORWARD;

class hkbRadialSelectorGenerator : public hkbGenerator {
public:
  virtual void updateSync(const hkbContext &context);

private:
  struct GeneratorInfo {
    hkbGenerator *m_generator;
    float m_angle, m_radialSpeed;
  };
  struct GeneratorPair {
    GeneratorInfo m_generators[2];
    float m_minAngle, m_maxAngle;
  };
  static float computeFractionOfInterval(float angle, float minAngle, float maxAngle) throw();
  hkArray<GeneratorPair> m_generatorPairs;
  float m_angle, m_radius;
  int m_currentGeneratorPairIndex, m_currentEndpointIndex;
  float m_currentFraction;
  hkBool m_hasSetLocalTime;
};

// src: PC_PDB_2019 0x141f53a30
void hkbRadialSelectorGenerator::updateSync(const hkbContext &context) {
  hkbBehaviorGraph *rootBehavior = context.getRootBehavior();
  const GeneratorPair &pair = m_generatorPairs[m_currentGeneratorPairIndex];
  if (!m_hasSetLocalTime) {
    if (m_currentEndpointIndex == -1) {
      m_currentFraction = computeFractionOfInterval(m_angle, pair.m_generators[0].m_angle, pair.m_generators[1].m_angle);
      const float radialSpeed = (1.0f - m_currentFraction) * pair.m_generators[0].m_radialSpeed +
                                m_currentFraction * pair.m_generators[1].m_radialSpeed;
      if (ENABLE_FAST_FORWARD && radialSpeed > 0.0f) {
        const float localTime = m_radius / radialSpeed;
        for (int i = 0; i < 2; i++) {
          hkQueue<hkbEvent> queue;
          rootBehavior->setActiveGeneratorLocalTime(context, pair.m_generators[i].m_generator, localTime);
        }
      }
    } else {
      const GeneratorInfo &info = pair.m_generators[m_currentEndpointIndex];
      if (ENABLE_FAST_FORWARD) {
        const float radialSpeed = info.m_radialSpeed;
        if (radialSpeed > 0.0f) {
          hkQueue<hkbEvent> queue;
          rootBehavior->setActiveGeneratorLocalTime(context, info.m_generator, m_radius / radialSpeed);
        }
      }
    }
    m_hasSetLocalTime = true;
  }
  hkbGeneratorSyncInfo &syncInfo = accessSyncInfo();
  if (m_currentEndpointIndex == -1) {
    hkbGeneratorSyncInfo **activeSyncInfos = hkAllocateStack<hkbGeneratorSyncInfo *>(2);
    float *activeBlendWeights = hkAllocateStack<float>(2);
    activeSyncInfos[0] = &static_cast<hkbGenerator *>(rootBehavior->getNodeClone(pair.m_generators[0].m_generator))->accessSyncInfo();
    activeSyncInfos[1] = &static_cast<hkbGenerator *>(rootBehavior->getNodeClone(pair.m_generators[1].m_generator))->accessSyncInfo();
    activeBlendWeights[0] = 1.0f - m_currentFraction;
    activeBlendWeights[1] = m_currentFraction;
    hkbSyncUtils::computePlaybackSpeeds(activeSyncInfos, activeBlendWeights, 2, 0, 0, 0, &syncInfo);
    hkDeallocateStack(activeBlendWeights, 2);
    hkDeallocateStack(activeSyncInfos, 2);
  } else {
    hkbGenerator *clone = static_cast<hkbGenerator *>(rootBehavior->getNodeClone(pair.m_generators[m_currentEndpointIndex].m_generator));
    hkString_memCpy(&syncInfo, clone->m_syncInfo, sizeof(hkbGeneratorSyncInfo));
    syncInfo.m_isMirrored = false;
  }
}
}   // namespace ns_hkbRadialSelectorGenerator_updateSync

// @f4 0x141f53e20
namespace ns_hkbRadialSelectorGenerator_chooseBestPair {
extern "C" float real_3f800000;
extern "C" float real_40800000;
extern "C" float real_40c90fdb;

float hkbRadialSelectorGenerator_computeFractionOfInterval(float value, float lower, float upper);

struct Inner {
    void* unk00;
    float angle;
    uint32_t unk0c;
};

struct Object {
    Inner children[2];
    float lower;
    float upper;
};

struct Generator {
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
    Object* entries;
    int32_t count;
    uint32_t unk94;
    float value;
    uint32_t unk9c;
    int32_t bestA;
    int32_t bestB;
};

static inline float Abs(float value)
{
    __m128 packed = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(_mm_load_ss(&value)), 1));
    packed = _mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(packed), 1));
    return _mm_cvtss_f32(packed);
}

static inline __m128 MinVec(float left, float right)
{
    return _mm_min_ss(_mm_load_ss(&left), _mm_load_ss(&right));
}

void hkbRadialSelectorGenerator_chooseBestPair(Generator* generator)
{
    int64_t count = generator->count;
    int32_t chosen = 0;
    int64_t i = 0;
    generator->bestA = -1;
    generator->bestB = -1;

    if (count > 0) {
        Object* entry = generator->entries;
        const float one = real_3f800000;
        const float zero = 0.0f;
        for (; i < count; ++i) {
            if (entry->children[1].unk00 != 0) {
                float fraction = hkbRadialSelectorGenerator_computeFractionOfInterval(generator->value, entry->lower, entry->upper);
                if (fraction >= zero && !(fraction > one)) {
                    generator->bestA = chosen;
                    return;
                }
            }
            ++chosen;
            ++entry;
        }
    }

    float best = real_40800000;
    uint32_t outer = 0;
    if (count > 0) {
        Object* entry = generator->entries;
        const float twoPi = real_40c90fdb;
        int64_t remaining = count;
        do {
            int32_t inner = 0;
            Inner* child = &entry->children[0];
            for (; inner < 2; ++inner, ++child) {
                if (child->unk00 == 0)
                    continue;
                float diff = generator->value - child->angle;
                float absDiff = Abs(diff);
                float wrapped = twoPi - absDiff;
                __m128 distanceVec = MinVec(absDiff, wrapped);
                float distance = _mm_cvtss_f32(distanceVec);
                if (distance >= best)
                    continue;
                best = distance;
                generator->bestA = outer;
                generator->bestB = inner;
            }
            ++outer;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_hkbRadialSelectorGenerator_chooseBestPair

// @f4 0x141f53fd0
namespace ns_hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f53fd0

extern char hkbGenerator_vftable[];
extern char hkbRadialSelectorGenerator_vftable[];

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
    unsigned char tail[0x0c];
};

struct hkbGeneratorPartitionInfo
{
    unsigned char data[0x38];
};

extern void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag);
extern void hkbGeneratorPartitionInfo_ctor_void(void* partitionInfo);

struct hkbRadialSelectorGenerator
{
    hkbNode base;
    hkbGeneratorPartitionInfo partitionInfo;
    unsigned char tail[0x48];

    hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag);
};

hkbRadialSelectorGenerator::hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(&base, flag);
    base.vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&partitionInfo);
    base.vtable = hkbRadialSelectorGenerator_vftable;
    if (flag.m_finishing != 0)
        base.flags = 0xe;
}
}   // namespace ns_hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag
