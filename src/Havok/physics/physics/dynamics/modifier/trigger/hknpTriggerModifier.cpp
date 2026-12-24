// Functions of Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>

// @f4 0x14177e8e0
namespace ns_hkMath_quadFabs_hknpTriggerModifier {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x14177e8e0
hkQuad hkMath::quadFabs(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace ns_hkMath_quadFabs_hknpTriggerModifier

// @f4 0x14177e900
namespace ns_hknpTriggerModifier_manifoldCreatedCallback {
struct hknpWorld;
struct hknpBodyQuality;
struct hknpMotionProperties;
struct hknpModifierManager;
struct hknpShapeTagCodec;
struct hknpTriangleShape;
struct hknpDeactivationThreadData;
struct hknpSolverStepInfo;
struct hknpDeactivationStepInfo;
struct hknpIdxRange;
template <class T> struct hknpGrid;
struct hknpSpaceSplitterData;
struct hkThreadLocalBlockStreamAllocator;
struct hknpCsContactJacInjector;
struct hknpCommandGrid;
struct hknpMaterial;
class hkCommand;
class hkBlockStreamCommandWriter;
struct hknpShape;
struct hkTransformf;
struct hknpManifold;

enum hknpContactSolverType {
    HKNP_CONTACT_SOLVER_TYPE_INVALID = 0
};

struct hknpBodyId {
    hknpBodyId() {}
    uint32_t m_serialAndIndex;
};

struct __declspec(align(16)) hknpInplaceTriangleShape {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70,
        unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
};

template <class T>
struct __declspec(align(16)) hkBlockStream {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70,
        unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8,
        unkF0, unkF8;
};

struct __declspec(align(16)) hkBlockStreamBaseLinkedRange {
    uint64_t unk00, unk08, unk10, unk18;
};

class hknpSimulationThreadContext {
public:
    hknpWorld* m_world;
    const hknpBodyQuality* m_qualities;
    unsigned int m_numQualities;
    uint32_t unk14;
    const hknpMaterial* m_materials;
    unsigned int m_numMaterials;
    uint32_t unk24;
    const hknpMotionProperties* m_motionProperties;
    hknpModifierManager* m_modifierManager;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpContactSolverType m_contactSolverType;
    uint32_t unk44;
    uint64_t unk48;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hknpTriangleShape* m_triangleShapePrototypes[2];
    hknpDeactivationThreadData* m_deactivationData;
    hknpSolverStepInfo* m_solverStepInfo;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    hknpGrid<hknpIdxRange>* m_cellIdxToGlobalSolverId;
    hknpSpaceSplitterData* m_spaceSplitterData;
    bool m_useHeapMemoryForJacobians;
    uint8_t unk269, unk26A, unk26B, unk26C, unk26D, unk26E, unk26F;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkBlockStream<hkCommand> m_commandBlockStream;
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
    hkBlockStreamBaseLinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 0x3a0, "layout");
static_assert(sizeof(hknpSimulationThreadContext) == 0x3e0, "layout");

class hkCommand {
public:
    hkCommand(unsigned char primaryType, unsigned short secondaryType, int sizeInBytes) {
        m_sizePaddedTo16 = static_cast<unsigned short>((sizeInBytes + 15) & ~15);
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

class hkBlockStreamCommandWriter {
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void exec(const hkCommand& command);
};

struct hknpBody {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t m_flags;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58;
    hknpBodyId m_id;
};

struct hknpMaterial {
    uint64_t unk00, unk08;
    uint8_t m_triggerType;
};

struct hknpCdBodyBase {
    const hknpBody* m_body;
    const void* unk08;
    const void* unk10;
    const void* unk18;
    const hknpMaterial* m_material;
    uint32_t m_shapeKey;
    uint32_t unk2C;
};

struct hknpCdBody : public hknpCdBodyBase {
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

static_assert(offsetof(hknpCdBody, m_leafShape) == 48, "layout");
static_assert(offsetof(hknpCdBody, m_transform) == 56, "layout");
static_assert(sizeof(hknpCdBody) == 64, "layout");

struct hknpManifoldCollisionCache {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t m_bodyAndMaterialFlags;
    uint64_t unk10, unk18;
    uint8_t unk20, unk21, unk22;
    uint8_t m_triggerFlags;
    uint32_t m_disabledModifiers;
    uint64_t unk28, unk30;
    uint16_t m_maxNumContacts;
    uint8_t m_numContacts;
};

struct hknpTriggerEvent : public hkCommand {
    enum Source {
        SOURCE_TRIGGER_VOLUME = 1
    };

    enum Status {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1
    };

    hknpTriggerEvent(
        hknpBodyId bodyIdA,
        hknpBodyId bodyIdB,
        Source source,
        Status status,
        uint32_t shapeKeyA,
        uint32_t shapeKeyB)
        : hkCommand(3, 0, sizeof(hknpTriggerEvent))
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
        m_source = static_cast<uint8_t>(source);
        m_status = static_cast<uint8_t>(status);
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    hknpBodyId m_bodyIds[2];
    uint8_t m_source;
    uint8_t m_status;
    uint32_t m_shapeKeys[2];
};

class hknpModifierSharedData;

class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        hknpManifold* m_manifold;
    };

    virtual ~hknpModifier();
    virtual void v1();
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA,
        const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info) = 0;
};

class hknpTriggerModifier : public hknpModifier {
public:
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA,
        const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info);
};

// src: PC_PDB_2019 0x14177e900
void hknpTriggerModifier::manifoldCreatedCallback(
    const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData&,
    const hknpCdBody& cdBodyA,
    const hknpCdBody& cdBodyB,
    ManifoldCreatedCallbackInput* __restrict info)
{
    hknpManifoldCollisionCache* __restrict cache = info->m_collisionCache;
    cache->m_bodyAndMaterialFlags |= 4;
    if ((cdBodyA.m_body->m_flags | cdBodyB.m_body->m_flags) & 0x10) {
        if (((cdBodyA.m_body->m_flags & 0x10) && cdBodyA.m_material->m_triggerType == 3) ||
            ((cdBodyB.m_body->m_flags & 0x10) && cdBodyB.m_material->m_triggerType == 3)) {
            cache->m_maxNumContacts = 0;
            cache->m_numContacts = 0;
            return;
        }
        cache->m_disabledModifiers |= 0x200;
        hknpTriggerEvent event(
            cdBodyA.m_body->m_id,
            cdBodyB.m_body->m_id,
            hknpTriggerEvent::SOURCE_TRIGGER_VOLUME,
            hknpTriggerEvent::STATUS_ENTERED,
            cdBodyA.m_shapeKey,
            cdBodyB.m_shapeKey);
        tl.m_commandWriter->exec(event);
        cache->m_triggerFlags |= 8;
    } else {
        cache->m_disabledModifiers |= 0x200;
    }
}
}   // namespace ns_hknpTriggerModifier_manifoldCreatedCallback

// @f4 0x14177ec00
namespace ns_hknpTriggerModifier_manifoldDestroyedCallback {
// src: PC_PDB_2019 0x14177ec00 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and enumerator names, layouts and virtual slots of the stand-in types below); the hknp classes are in source files the
// Havok 2014.1.0 SDK does not ship

struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155 (class, members m_sizePaddedTo16, m_filterBits, m_primaryType and m_secondaryType, the constructor): the header of a queued command
class hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3
    };

    hkCommand(PrimaryType primaryType, unsigned short secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(static_cast<unsigned short>((sizeInBytes + 15) & ~15)), m_filterBits(0), m_primaryType(static_cast<unsigned char>(primaryType)), m_secondaryType(secondaryType)
    {
    }

    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

// src: PDB 1.10.155 (struct, the event type enumeration with its first enumerator, the constructor)
struct hknpEvent : public hkCommand
{
    enum EventType
    {
        TRIGGER = 0
    };

    hknpEvent(EventType type, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, static_cast<unsigned short>(type), sizeInBytes) {}
};

// src: PDB 1.10.155 (struct, member m_bodyIds, the constructor)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(EventType type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpEvent(type, sizeInBytes)
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
    }

    hknpBodyId m_bodyIds[2];
};

// src: PDB 1.10.155 (struct, enumerations Source and Status, members m_source, m_status and m_shapeKeys, the constructor)
struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
    enum Source
    {
        SOURCE_BROAD_PHASE = 0,
        SOURCE_NARROW_PHASE = 1,
        SOURCE_CONTACT_SOLVER = 2
    };

    enum Status
    {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1,
        STATUS_UPDATED = 2
    };

    hknpTriggerEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB, Source source, Status status)
        : hknpBinaryBodyEvent(TRIGGER, sizeof(hknpTriggerEvent), bodyIdA, bodyIdB), m_source(static_cast<unsigned char>(source)), m_status(static_cast<unsigned char>(status))
    {
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    unsigned char m_source;
    unsigned char m_status;
    unsigned int m_shapeKeys[2];
};

// src: PDB 1.10.155 (class, the command writer's exec slot): the stream the physics threads queue their commands into
class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void exec(const hkCommand& command);

    unsigned char unknown008b[0x30];
};

// src: PDB 1.10.155 (class, member m_commandWriter)
class hknpSimulationThreadContext
{
public:
    unsigned char unknown000[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;
    unsigned char unknown3a8[0x38];
};

class hknpModifierSharedData
{
public:
    unsigned char unknown000[0x30];
};

class hknpBody
{
public:
    unsigned char unknown000[0x60];
    hknpBodyId m_id;
    unsigned char unknown064[0x1c];
};

// src: PDB 1.10.155 (struct, members m_body and m_shapeKey)
struct hknpCdBodyBase
{
    const hknpBody* m_body;
    unsigned char unknown008[0x20];
    unsigned int m_shapeKey;
    unsigned char unknown02c[4];
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        AABBS_DONT_OVERLAP = 0
    };
};

// src: PDB 1.10.155 (struct, members m_qualityFlagsOrTriggerFlags and m_manifoldSolverInfo with its flags byte, the two enumerations)
struct hknpManifoldCollisionCache
{
    enum QualityFlag
    {
        CUSTOM_NO_SHAPE_KEY_IN_CACHE = 0x4000
    };

    enum SolverFlag
    {
        WAS_TRIGGER_ENTERED = 8,
        WAS_TRIGGER_PENETRATING = 0x10
    };

    unsigned char unknown000[0xe];
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char unknown010[0x13];
    unsigned char m_solverFlags;
    unsigned char unknown024[0x2c];
};

// src: PDB 1.10.155 (class, base, manifoldDestroyedCallback)
class hknpModifier
{
public:
    virtual ~hknpModifier();
};

class hknpTriggerModifier : public hknpModifier
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
};

void hknpTriggerModifier::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                                    const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason)
{
    if (cache->m_solverFlags & hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED)
    {
        const unsigned int keyB = (cache->m_qualityFlagsOrTriggerFlags & hknpManifoldCollisionCache::CUSTOM_NO_SHAPE_KEY_IN_CACHE) ? 0xffffffff : cdBodyB.m_shapeKey;
        const unsigned int keyA = (cache->m_qualityFlagsOrTriggerFlags & hknpManifoldCollisionCache::CUSTOM_NO_SHAPE_KEY_IN_CACHE) ? 0xffffffff : cdBodyA.m_shapeKey;

        hknpTriggerEvent event(cdBodyA.m_body->m_id, keyA, cdBodyB.m_body->m_id, keyB, hknpTriggerEvent::SOURCE_NARROW_PHASE, hknpTriggerEvent::STATUS_EXITED);
        tl.m_commandWriter->exec(event);
    }

    cache->m_solverFlags &= ~(hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED | hknpManifoldCollisionCache::WAS_TRIGGER_PENETRATING);
}
}   // namespace ns_hknpTriggerModifier_manifoldDestroyedCallback

// @f4 0x14177eca0
namespace ns_hknpTriggerModifier_postContactJacobianSetup {
extern uint64_t hknpContactJacobianUtil_accessPointEffectiveMass(uint32_t, uint64_t, uint32_t);

void hknpTriggerModifier_postContactJacobianSetup(uint64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,uint64_t argument5,uint64_t argument6,int * argument7,uint64_t argument8)
{
  uint32_t *value1;
  int value2;

  value2 = 0;
  if (0 < *argument7) {
    do {
      value1 = (uint32_t *)hknpContactJacobianUtil_accessPointEffectiveMass((uint32_t)(*(uint32_t *)(argument2 + 0x40)), (uint64_t)(argument8), (uint32_t)(value2));
      value2 = value2 + 1;
      *value1 = 0x3f800000;
    } while (value2 < *argument7);
  }
  return;
}
}   // namespace ns_hknpTriggerModifier_postContactJacobianSetup
