// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141eea350
namespace ns_hkbLayerGenerator_collectBindables {
struct Visitor {
    virtual void unk00(void* arg);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg);
};

struct Visitable {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg);
};

struct Container {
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
    Visitable** items;
    int count;
};

void hkbLayerGenerator_collectBindables(Container* container, Visitor* visitor)
{
    visitor->unk00(container);

    int count = container->count;
    for (int i = 0; i < count; ++i) {
        Visitable* item = container->items[i];
        item->unk20(visitor);
    }
}
}   // namespace ns_hkbLayerGenerator_collectBindables

// @f4 0x141eeaa40
namespace ns_hkbLayerGenerator_getMaxNumChildren {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    int m90; // +0x90
    uint8_t pad94[0x8];
    int m9c; // +0x9c
};


int hkbLayerGenerator_getMaxNumChildren(Object* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        return apArg1->m9c;
    }
    return apArg1->m90;
}
}   // namespace ns_hkbLayerGenerator_getMaxNumChildren

// @f4 0x141eeaa60
namespace ns_hkbLayerGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbLayer {
public:
  char m_layerPad[0x30];
  hkbGenerator *m_generator;
};
struct LayerInternalState {
  float m_weight;
  float m_timeElapsed;
  float m_onFraction;
  char m_fadingState;
  hkBool m_useMotion;
  hkBool m_syncNextFrame;
  hkBool m_isActive;
};
class hkbLayerGenerator : public hkbGenerator {
public:
  hkArray<hkbLayer *> m_layers;
  short m_indexOfSyncMasterChild;
  char m_flags;
  int m_numActiveLayers;
  hkArray<LayerInternalState> m_layerInternalStates;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141eeaa60
void hkbLayerGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  unsigned int activeOnly = flags & 1;
  if (activeOnly && m_layerInternalStates.getSize() != m_layers.getSize())
    return;
  int count = 0;
  long long i = 0;
  const long long n = m_layers.getSize();
  for (; i < n; ++i) {
    if (activeOnly && !m_layerInternalStates.begin()[i].m_isActive)
      continue;
    childrenInfo.m_childInfos.setSize(count + 1);
    childrenInfo.m_childInfos[count++].m_node = m_layers.begin()[i]->m_generator;
  }
}
}   // namespace ns_hkbLayerGenerator_getChildren

// @f4 0x141eeae70
namespace ns_hkbLayerGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbLayerGenerator_ctor_hkbLayerGenerator(uint64_t, uint64_t);

void hkbLayerGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb8));
  if (value1 == 0) {
    return;
  }
  hkbLayerGenerator_ctor_hkbLayerGenerator((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbLayerGenerator_cloneNode

// @f4 0x141eeaec0
namespace ns_hkbLayerGenerator_getActiveEvents {
class Object_141ee8730;

extern Object_141ee8730 hkContainerHeapAllocator_s_alloc;

void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void* stream, const char* name, uint64_t value, int flag);

struct Object_141eeaec0 {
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
    int32_t field50;
    int32_t field54;
};

struct Container {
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
    Object_141eeaec0** entries;
    int32_t count;
};

void hkbLayerGenerator_getActiveEvents(Container* container, void* stream)
{
    int count = container->count;
    for (int i = 0; i < count; ++i) {
        Object_141eeaec0* entry = container->entries[i];
        if (entry->field50 >= 0)
            hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(stream, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc), entry->field50, 1);
        if (entry->field54 >= 0)
            hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(stream, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc), entry->field54, 1);
    }
}
}   // namespace ns_hkbLayerGenerator_getActiveEvents

// @f4 0x141eeaf70
namespace ns_hkbLayerGenerator_generate {
class hkaSkeleton;
class hkQsTransformf;
class hkbGeneratorOutput;
struct hkbPoseData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int16_t m_poseOffset;   // 14
    const hkQsTransformf* getPose() const { return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) + m_poseOffset); }
};
struct hkbPoseHolder { const hkbPoseData* m_data; };
struct hkbCharacterSetup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    const hkaSkeleton* m_animationSkeleton;   // 20
};
class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    const hkbPoseHolder* m_poseHolder;   // 30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    const hkbCharacterSetup* m_setup;    // 78
};
class hkbContext { public: hkbCharacter* m_character; };
class hkbGenerator {
public:
    virtual ~hkbGenerator();
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};
class hkbLayerGenerator : public hkbGenerator {
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};
class hkbLayerGeneratorUtils {
public:
    static void generateInternal(const hkbLayerGenerator& gen, const hkaSkeleton& skeleton, const hkQsTransformf& referencePose, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x141eeaf70
void hkbLayerGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float) const {
    const hkbCharacter* character = context.m_character;
    hkbLayerGeneratorUtils::generateInternal(*this, *character->m_setup->m_animationSkeleton, *character->m_poseHolder->m_data->getPose(), activeChildrenOutput, output);
}
}   // namespace ns_hkbLayerGenerator_generate

// @f4 0x141eeafa0
namespace ns_hkbLayerGenerator_canRecycleOutput {
struct Object;

struct Object
{
    uint8_t pad0[0x9c];
    int m9c; // +0x9c
};


bool hkbLayerGenerator_canRecycleOutput(Object* apArg1)
{
    return (apArg1->m9c == 1);
}
}   // namespace ns_hkbLayerGenerator_canRecycleOutput
