// Functions of bshavok/bhkCollisionFilter in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x141d88e60
namespace ns_bhkCollisionFilter_IsCollisionEnabled {
class CFilter
{
public:
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline bool GetLinked() const { return (uiFilter >> 15) & 1; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }
    __forceinline unsigned int GetSystemPart() const { return (uiFilter >> 8) & 0x1f; }

    unsigned int uiFilter;
};

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    char m_pad8[0x18 - 0x8];
};

class bhkCollisionFilter : public hknpCollisionFilter
{
public:
    bool IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const;

    char m_pad18[0x1c - 0x18];
    unsigned int uiNextGroup;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
};

// src: PC_PDB_2019 0x141d88e60
bool bhkCollisionFilter::IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const
{
    unsigned int uiLayerA = aInfoA.GetLayer();
    if (aInfoA.GetNoCollision() || aInfoB.GetNoCollision())
        return false;
    if (!aInfoA.GetGroup() || !aInfoB.GetGroup())
        return true;
    unsigned int uiLayerB = aInfoB.GetLayer();
    if ((aInfoA.uiFilter ^ aInfoB.uiFilter) & 0xffff0000)
    {
        if ((uiLayerA == 30 ? aInfoA.GetLinked() : false) || (uiLayerB == 30 ? aInfoB.GetLinked() : false))
        {
            if (!(ulTriggerVolume & (1ui64 << uiLayerA)) && !(ulTriggerVolume & (1ui64 << uiLayerB)))
                return false;
            return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
        }
        return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
    }
    if (!(iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)))
        return false;
    if (uiLayerA == 30 ? aInfoA.GetLinked() : false)
        return false;
    if (uiLayerB == 30 ? aInfoB.GetLinked() : false)
        return false;
    if ((aInfoA.uiFilter & aInfoB.uiFilter) & 0x8000)
        return abs(int(aInfoA.GetSystemPart() - aInfoB.GetSystemPart())) != 1;
    if (uiLayerA != 8 && (uiLayerA - 32) > 1)
        return false;
    if (uiLayerB != 8 && (uiLayerB - 32) > 1)
        return false;
    uiLayerA = aInfoA.GetSystemPart();
    uiLayerB = aInfoB.GetSystemPart();
    return (uiPartFlagA[uiLayerA] & (1 << uiLayerB)) != 0;
}
}   // namespace ns_bhkCollisionFilter_IsCollisionEnabled

// @f4 0x141d88fd0
namespace ns_bhkCollisionFilter_GetDebugColor {
extern const float real_3b808081;

struct Palette
{
    char pad[0x5b0];
    uint32_t colors[128];   // 0x5b0

    void bhkCollisionFilter_GetDebugColor(uint32_t index, float* out);
};

void Palette::bhkCollisionFilter_GetDebugColor(uint32_t index, float* out)
{
    uint32_t c = colors[index & 0x7f];
    float scale = real_3b808081;
    out[0] = (float)(c & 0xff) * scale;
    out[1] = (float)((c >> 8) & 0xff) * scale;
    out[2] = (float)((c >> 16) & 0xff) * scale;
}
}   // namespace ns_bhkCollisionFilter_GetDebugColor

// @f4 0x141d89040
namespace ns_bhkCollisionFilter_FindLayerByName {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};

enum COL_LAYER : int;

class bhkCollisionFilter {
public:
    bool FindLayerByName(const BSFixedString& name, COL_LAYER& layer) const;

private:
    char filterData[0x3B0];
    BSFixedString layerNames[64];
};

// src: PC_PDB_2019 0x141d89040
bool bhkCollisionFilter::FindLayerByName(const BSFixedString& name, COL_LAYER& layer) const
{
    bool found = false;
    for (unsigned int i = 0; i < 64 && !found; ++i) {
        if (name == layerNames[i]) {
            found = true;
            layer = static_cast<COL_LAYER>(i);
        }
    }
    return found;
}
}   // namespace ns_bhkCollisionFilter_FindLayerByName

// @f4 0x141d890b0
namespace ns_bhkCollisionFilter_filterBodyPairs {
// src: Reasoned representation of the 32-bit body index.
struct hknpBodyId
{
    int m_value;
};

// src: PC_PDB_2019 0x141d890b0
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

// src: PC_PDB_2019 0x141d88e60
class CFilter
{
public:
    unsigned int m_value;  // src: Reasoned name for the packed collision filter.
};

// src: Reasoned layout of the transform and collision filter within a physics body.
class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    CFilter m_collisionFilterInfo;
    std::aligned_storage<72, 8>::type m_broadPhaseAndMotionState;
};

static_assert(sizeof(hknpBody) == 144, "Unexpected body size");

class hknpWorld;

// src: Reasoned partial layout of the body manager and its body storage.
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    int m_numAllocatedBodies;
    int m_peakBodyIndex;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    std::aligned_storage<168, 8>::type m_bodyManagementState;
};

// src: PC_PDB_2019 0x1414b2500 and 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: Reasoned scope for the world read-access protocol.
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpModifierManager;
class hkBlockStreamAllocator;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;

// src: PC_PDB_2019 0x141d890b0
class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.m_value];
    }

private:
    hknpBodyManager m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    std::aligned_storage<96, 16>::type m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 16>::type m_lastFrameContactData;
    int m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    __declspec(align(8)) mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d890b0
class bhkCollisionFilter
{
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;
    bool IsCollisionEnabled(CFilter bodyA, CFilter bodyB) const;  // src: PC_PDB_2019 0x141d88e60
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;  // src: PC_PDB_2019 pinstanceS

// src: PC_PDB_2019 0x141d890b0
int bhkCollisionFilter::filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* output = pairs;
    const hknpBodyIdPair* input = pairs;
    for (int index = 0; index < numPairs; ++index, ++input)
    {
        const CFilter& filterA = world.getBody(input->m_bodyA).m_collisionFilterInfo;
        const CFilter& filterB = world.getBody(input->m_bodyB).m_collisionFilterInfo;

        if (BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->IsCollisionEnabled(filterA, filterB))
        {
            output->m_bodyA = input->m_bodyA;
            output->m_bodyB = input->m_bodyB;
            ++output;
        }
    }
    return static_cast<int>(output - pairs);
}
}   // namespace ns_bhkCollisionFilter_filterBodyPairs

// @f4 0x141d891a0
namespace ns_bhkCollisionFilter_isCollisionEnabled_uchar {
class bhkCollisionFilter;

bool bhkCollisionFilter_isCollisionEnabled_uchar(const bhkCollisionFilter*)
{
    return true;
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_uchar

// @f4 0x141d891b0
namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpBodyId {
class bhkCollisionFilter;

// src: RTTI (slot 6 of bhkCollisionFilter's vtable); the function's name is not known. It returns true.
bool bhkCollisionFilter_isCollisionEnabled_hknpBodyId(bhkCollisionFilter* object)
{
    return true;
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpBodyId

// @f4 0x141d891c0
namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpQueryFilterData {
struct Arg2;
struct Arg3;

struct Arg2
{
	char pad00[0x4];
	unsigned int u4;
};

struct Arg3
{
	char pad00[0x44];
	unsigned int u44;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void bhkCollisionFilter_IsCollisionEnabled(unsigned __int64, unsigned int, unsigned int);

void bhkCollisionFilter_isCollisionEnabled_hknpQueryFilterData(void*, void*, Arg2* apArg2, Arg3* apArg3)
{
	bhkCollisionFilter_IsCollisionEnabled(BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter, apArg2->u4, apArg3->u44);
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpQueryFilterData

// @f4 0x141d891e0
namespace ns_bhkCollisionFilter_isCollisionEnabled_bool {
struct Arg3;
struct Arg4;

struct Arg3
{
	char pad00[0x4];
	unsigned int u4;
};

struct Arg4
{
	char pad00[0x4];
	unsigned int u4;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void bhkCollisionFilter_IsCollisionEnabled(unsigned __int64, unsigned int, unsigned int);

void bhkCollisionFilter_isCollisionEnabled_bool(void*, void*, void*, Arg3* apArg3, Arg4* apArg4)
{
	bhkCollisionFilter_IsCollisionEnabled(BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter, apArg3->u4, apArg4->u4);
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_bool

// @f4 0x141d89200
namespace ns_bhkCollisionFilter_InitFlags {
enum BodyPart {
    Other = 0,
    Head = 1,
    Body = 2,
    Spine1 = 3,
    Spine2 = 4,
    LeftUpperArm = 5,
    LeftForearm = 6,
    LeftHand = 7,
    LeftThigh = 8,
    LeftCalf = 9,
    LeftFoot = 10,
    RightUpperArm = 11,
    RightForearm = 12,
    RightHand = 13,
    RightThigh = 14,
    RightCalf = 15,
    RightFoot = 16,
    Tail = 17,
    Shield = 18,
    Quiver = 19,
    Weapon = 20,
    Ponytail = 21,
    Wing = 22,
    Pack = 23,
    Chain = 24,
    AddonHead = 25,
    AddonChest = 26,
    AddonArm = 27,
    AddonLeg = 28
};

enum CollisionLayer {
    Unidentified = 0,
    Static = 1,
    AnimStatic = 2,
    Transparent = 3,
    Clutter = 4,
    WeaponLayer = 5,
    Projectile = 6,
    Spell = 7,
    Biped = 8,
    Trees = 9,
    Props = 10,
    Water = 11,
    Trigger = 12,
    Terrain = 13,
    Trap = 14,
    NonCollidable = 15,
    CloudTrap = 16,
    Ground = 17,
    Portal = 18,
    DebrisSmall = 19,
    DebrisLarge = 20,
    AcousticSpace = 21,
    ActorZone = 22,
    ProjectileZone = 23,
    GasTrap = 24,
    ShellCasing = 25,
    TransparentSmall = 26,
    InvisibleWall = 27,
    TransparentSmallAnim = 28,
    ClutterLarge = 29,
    CharacterController = 30,
    StairHelper = 31,
    DeadBiped = 32,
    BipedWithoutController = 33,
    AvoidBox = 34,
    CollisionBox = 35,
    CameraSphere = 36,
    DoorDetection = 37,
    ConeProjectile = 38,
    CameraPick = 39,
    ItemPick = 40,
    LineOfSight = 41,
    PathPick = 42,
    UnusedLayer0 = 43,
    UnusedLayer1 = 44,
    SpellExplosion = 45,
    DroppingPick = 46
};

inline uint32_t PartBit(BodyPart part) { return uint32_t(1) << part; }
inline uint64_t LayerBit(CollisionLayer layer) { return uint64_t(1) << layer; }

struct CollisionFilter {
    std::aligned_storage<0x18, 8>::type baseFilter;
    uint32_t systemGroup;
    uint32_t nextSystemGroup;
    uint32_t partContacts[32];
    uint32_t layerResponse[64];
    uint64_t layerContacts[64];

    void SetPartPair(BodyPart first, BodyPart second, bool enabled)
    {
        uint32_t& firstMask = partContacts[first];
        uint32_t& secondMask = partContacts[second];
        if (enabled) {
            firstMask |= PartBit(second);
            secondMask |= PartBit(first);
        } else {
            firstMask &= ~PartBit(second);
            secondMask &= ~PartBit(first);
        }
    }

    void SetLayerPair(CollisionLayer first, CollisionLayer second, bool enabled)
    {
        uint64_t& firstMask = layerContacts[first];
        uint64_t& secondMask = layerContacts[second];
        if (enabled) {
            firstMask |= LayerBit(second);
            secondMask |= LayerBit(first);
        } else {
            firstMask &= ~LayerBit(second);
            secondMask &= ~LayerBit(first);
        }
    }
};

void bhkCollisionFilter_SetLayerCollision(CollisionFilter* filter, CollisionLayer first, CollisionLayer second, bool enabled);
void bhkCollisionFilter_SetMultiLayerCollision(CollisionFilter* filter, CollisionLayer layer, uint64_t mask);

void bhkCollisionFilter_InitFlags(CollisionFilter* filter)
{
    memset(filter->partContacts, 0, sizeof(filter->partContacts));
    memset(filter->layerContacts, 0xff, sizeof(filter->layerContacts));
    memset(filter->layerResponse, 0, sizeof(filter->layerResponse));
    filter->SetPartPair(BodyPart::Head, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::LeftUpperArm, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::LeftUpperArm, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::LeftThigh, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftCalf, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::LeftCalf, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftCalf, BodyPart::Body, true);
    filter->SetPartPair(BodyPart::LeftFoot, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftFoot, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::RightUpperArm, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::RightUpperArm, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::RightCalf, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightCalf, BodyPart::Body, true);
    filter->SetPartPair(BodyPart::RightFoot, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightFoot, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::RightFoot, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftUpperArm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightUpperArm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Head, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Spine2, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Spine1, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Body, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Shield, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Weapon, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Ponytail, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::Spine2, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::Spine1, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::Body, true);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Portal, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CameraSphere, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::DroppingPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Portal, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trap, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Ground, false);
    filter->layerContacts[CollisionLayer::AcousticSpace] &= 0xffffffffffdeffffull;
    filter->layerContacts[CollisionLayer::CloudTrap] &= ~LayerBit(CollisionLayer::AcousticSpace);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CharacterController, true);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraSphere, true);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Water, true);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Unidentified, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trap, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Ground, false);
    filter->layerContacts[CollisionLayer::Portal] &= 0xfffffffffffaffffull;
    filter->layerContacts[CollisionLayer::CloudTrap] &= ~LayerBit(CollisionLayer::Portal);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trap, false);
    filter->layerContacts[CollisionLayer::NonCollidable] &= 0xfffffffffffd7fffull;
    filter->layerContacts[CollisionLayer::Ground] &= ~LayerBit(CollisionLayer::NonCollidable);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Water, true);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trap, false);
    filter->layerContacts[CollisionLayer::CameraSphere] &= 0xffffffeffffdffffull;
    filter->layerContacts[CollisionLayer::Ground] &= ~LayerBit(CollisionLayer::CameraSphere);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Trigger, false);
    filter->layerContacts[CollisionLayer::CameraPick] &= 0xffffff7ffffff7ffull;
    filter->layerContacts[CollisionLayer::Water] &= ~LayerBit(CollisionLayer::CameraPick);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Trap, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::LineOfSight, false);
    filter->layerContacts[CollisionLayer::AvoidBox] &= 0xfffffffbfffffffdull;
    filter->layerContacts[CollisionLayer::Static] &= ~LayerBit(CollisionLayer::AvoidBox);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::LineOfSight, false);
    filter->layerContacts[CollisionLayer::CollisionBox] &= 0xfffffff7ffffffefull;
    filter->layerContacts[CollisionLayer::Clutter] &= ~LayerBit(CollisionLayer::CollisionBox);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::CameraSphere, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::PathPick, false);
    filter->layerContacts[CollisionLayer::SpellExplosion] &= ~LayerBit(CollisionLayer::SpellExplosion);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetMultiLayerCollision(filter, CollisionLayer::BipedWithoutController, 0x40400004f0ull);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Water, false);
    filter->layerContacts[CollisionLayer::Trigger] &= 0xffffffffffffcfffull;
    filter->layerContacts[CollisionLayer::Terrain] &= ~LayerBit(CollisionLayer::Trigger);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::ActorZone, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::CollisionBox, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::DroppingPick, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Unidentified, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Static, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Trees, CollisionLayer::Water, false);
    filter->layerContacts[CollisionLayer::Props] &= ~LayerBit(CollisionLayer::Water);
    filter->layerContacts[CollisionLayer::Water] &= 0xfffffffffffff3ffull;
    filter->SetLayerPair(CollisionLayer::Terrain, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::CloudTrap, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Ground, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::InvisibleWall, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::StairHelper, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::DoorDetection, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Static, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::AnimStatic, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Projectile, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Trees, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Props, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Terrain, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Trap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Ground, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::DebrisLarge, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::ActorZone, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::ProjectileZone, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::SpellExplosion, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ActorZone, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Static, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::AnimStatic, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::DeadBiped, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Trees, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Props, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Terrain, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Trap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Ground, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::DebrisLarge, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::ActorZone, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::ProjectileZone, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::CharacterController, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::SpellExplosion, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ProjectileZone, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Static, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::AnimStatic, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::DeadBiped, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Trees, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Props, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Terrain, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Trap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Ground, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::DebrisLarge, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::AcousticSpace, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::ActorZone, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::ProjectileZone, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::GasTrap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::GasTrap, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::Projectile, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::CharacterController, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::ShellCasing, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::Spell, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::Spell, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::Spell, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::Spell, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::Spell, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::Projectile, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::DeadBiped, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::SpellExplosion, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::DroppingPick, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(filter, CollisionLayer::InvisibleWall, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetMultiLayerCollision(filter, CollisionLayer::DoorDetection, 0x10000004ull);
    bhkCollisionFilter_SetMultiLayerCollision(filter, CollisionLayer::StairHelper, 0x40000000ull);
    filter->layerResponse[CollisionLayer::Terrain] = 3;
    filter->layerResponse[CollisionLayer::Trees] = 4;
    filter->layerResponse[CollisionLayer::Water] = 2;
}
}   // namespace ns_bhkCollisionFilter_InitFlags

// @f4 0x141d8b5b0
namespace ns_bhkCollisionFilter_SetPartCollision {
// Field subset of bhkCollisionFilter used here. // src: PDB 1.10.155
struct CollisionFilter
{
	unsigned char reserved[0x20];
	unsigned int uiPartFlagA[32]; // src: PDB 1.10.155
};

// bhkCollisionFilter::SetPartCollision // src: PDB 1.10.155
void bhkCollisionFilter_SetPartCollision(CollisionFilter* filter, int partA, int partB, bool abSet)
{
	if ( abSet )
	{
		filter->uiPartFlagA[partA] |= 1u << partB;
		filter->uiPartFlagA[partB] |= 1u << partA;
	}
	else
	{
		filter->uiPartFlagA[partA] &= ~(1u << partB);
		filter->uiPartFlagA[partB] &= ~(1u << partA);
	}
}
}   // namespace ns_bhkCollisionFilter_SetPartCollision

// @f4 0x141d8b620
namespace ns_bhkCollisionFilter_SetLayerCollision {
struct Matrix {
    char pad[0x1a0]; unsigned __int64 rows[64];
    void bhkCollisionFilter_SetLayerCollision(int a, int b, bool set);
};
void Matrix::bhkCollisionFilter_SetLayerCollision(int a, int b, bool set) {
    if (set) {
        rows[a] |= 1ULL << b;
        rows[b] |= 1ULL << a;
    } else {
        rows[a] &= ~(1ULL << b);
        rows[b] &= ~(1ULL << a);
    }
}
}   // namespace ns_bhkCollisionFilter_SetLayerCollision

// @f4 0x141d8b6a0
namespace ns_bhkCollisionFilter_SetMultiLayerCollision {
struct Object
{
    uint8_t unknown000[0x1a0];
    uint64_t bits[0x2f];
};

void bhkCollisionFilter_SetMultiLayerCollision(Object* object, int index, uint64_t value)
{
    uint64_t mask = 1;
    uint64_t slot = mask << index;
    object->bits[index] = value;
    uint64_t* bits = &object->bits[0];
    uint64_t count = 0x2f;
    do
    {
        if ((value & mask) != 0)
            *bits |= slot;
        else
            *bits &= ~slot;
        mask += mask;
        ++bits;
        --count;
    } while (count != 0);
}
}   // namespace ns_bhkCollisionFilter_SetMultiLayerCollision

// @f4 0x141d8b6f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBSCustomCollisionFilter_filterBodyPairs {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
}

struct hknpQueryFilterData
{
    unsigned short m_materialId;
    unsigned short m_pad2;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

class CFilter
{
public:
    __forceinline CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

static __forceinline CFilter SelectFilter(CFilter aFilterA, CFilter aFilterB)
{
    return (aFilterA.uiFilter == 0xffffffff) ? aFilterB : aFilterA;
}


struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char m_data[0x10];
};

struct hknpBody
{
    char m_pad0[0x44];
    unsigned int m_collisionFilterInfo;
    char m_pad48[0x90 - 0x48];
};

struct ReadGuard
{
    __forceinline ReadGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[bodyId.value()];
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;

    char m_pad8[0x18 - 0x8];
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;

    __forceinline bool IsCollisionEnabled(unsigned int auiFilterA, unsigned int auiFilterB) const
    {
        CFilter filter = SelectFilter(auiFilterA, auiFilterB);
        if (IgnoreNoCollisionFlag || !filter.GetNoCollision())
        {
            unsigned int uiGroup = filter.GetGroup();
            if (!uiGroup)
                return true;
            if ((CustomFilter.GetGroup() ^ uiGroup) != 0)
                return (CollideAgainstLayers & (1ui64 << filter.GetLayer())) ? true : false;
        }
        return false;
    }

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 0x141d8b6f0
int hknpBSCustomCollisionFilter::filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* pOut = pairs;
    hknpBodyIdPair* pIn = pairs;
    for (int i = 0; i < numPairs; ++i, ++pIn)
    {
        const hknpBody& bodyA = world.getBody(pIn->m_bodyA);
        const hknpBody& bodyB = world.getBody(pIn->m_bodyB);
        if (IsCollisionEnabled(bodyA.m_collisionFilterInfo, bodyB.m_collisionFilterInfo))
        {
            *pOut = *pIn;
            ++pOut;
        }
    }
    return (int)(pOut - pairs);
}
}   // namespace ns_hknpBSCustomCollisionFilter_filterBodyPairs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d8b840
namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_uchar {
// Constant affirmative answer for the interior-cell world location query.
bool hknpBSCustomCollisionFilter_isCollisionEnabled_uchar()
{
    return true;
}
}   // namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_uchar

// @f4 0x141d8b850
namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_hknpBodyId {
// Constant affirmative answer for the interior-cell world location query.
bool hknpBSCustomCollisionFilter_isCollisionEnabled_hknpBodyId()
{
    return true;
}
}   // namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_hknpBodyId

// @f4 0x141d8b860
namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_hknpQueryFilterData {
namespace hknpCollisionQueryType {
enum Enum : int;
}

struct hknpQueryFilterData {
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput : hknpQueryFilterData {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;

    hkUint8 m_type;
};

class CFilter {
public:
    CFilter(hkUint32 bits) : m_filterInfo(bits) {}

    bool isInvalid() const { return m_filterInfo == 0xffffffffu; }
    bool collisionDisabled() const { return ((m_filterInfo >> 14) & 1) != 0; }
    hkUint32 systemGroupBits() const { return m_filterInfo & 0xffff0000u; }
    hkUint32 layer() const { return m_filterInfo & 0x7f; }

private:
    hkUint32 m_filterInfo;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;

private:
    bool IsCollisionEnabled(CFilter a, CFilter b) const;
    hkUint64 m_layerMask;
    CFilter m_filter;
    bool m_includeDisabled;
};

inline bool hknpBSCustomCollisionFilter::IsCollisionEnabled(CFilter a, CFilter b) const {
    const CFilter target = a.isInvalid() ? b : a;
    if (!m_includeDisabled && target.collisionDisabled())
        return false;
    const hkUint32 group = target.systemGroupBits();
    if (!group)
        return true;
    return (m_filter.systemGroupBits() ^ group)
               ? (m_layerMask & (hkUint64(1) << target.layer())) != 0
               : false;
}

// src: PC_PDB_2019 0x141d8b860
bool hknpBSCustomCollisionFilter::isCollisionEnabled(
    hknpCollisionQueryType::Enum, const hknpQueryFilterData& query, const hknpBody& body) const {
    return IsCollisionEnabled(query.m_collisionFilterInfo, body.m_collisionFilterInfo);
}
}   // namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_hknpQueryFilterData

// @f4 0x141d8b8d0
namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_bool {
struct hknpBody;
class hknpShape;

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
}

struct hknpQueryFilterData
{
    unsigned short m_materialId;
    unsigned short m_pad2;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

class CFilter
{
public:
    __forceinline CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

static __forceinline CFilter SelectFilter(CFilter aFilterA, CFilter aFilterB)
{
    return (aFilterA.uiFilter == 0xffffffff) ? aFilterB : aFilterA;
}


class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
        const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const = 0;

    char m_pad8[0x18 - 0x8];
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
        const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const;

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 0x141d8b8d0
bool hknpBSCustomCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
    const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const
{
    CFilter filter = SelectFilter(arShapeInputA.m_filterData.m_collisionFilterInfo,
        arShapeInputB.m_filterData.m_collisionFilterInfo);
    if (IgnoreNoCollisionFlag || !filter.GetNoCollision())
    {
        unsigned int uiGroup = filter.GetGroup();
        if (!uiGroup)
            return true;
        if ((CustomFilter.GetGroup() ^ uiGroup) != 0)
            return (CollideAgainstLayers & (1ui64 << filter.GetLayer())) ? true : false;
    }
    return false;
}
}   // namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_bool

// @f4 0x141d8b950
namespace ns_hknpBSCustomCollisionFilter_IsCollisionEnabled {
namespace hknpCollisionQueryType {
enum Enum : int;
}

struct hknpQueryFilterData {
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput : hknpQueryFilterData {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;

    hkUint8 m_type;
};

class CFilter {
public:
    CFilter(hkUint32 bits) : m_filterInfo(bits) {}

    bool isInvalid() const { return m_filterInfo == 0xffffffffu; }
    bool collisionDisabled() const { return ((m_filterInfo >> 14) & 1) != 0; }
    hkUint32 systemGroupBits() const { return m_filterInfo & 0xffff0000u; }
    hkUint32 layer() const { return m_filterInfo & 0x7f; }

private:
    hkUint32 m_filterInfo;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;

private:
    bool IsCollisionEnabled(CFilter a, CFilter b) const;
    hkUint64 m_layerMask;
    CFilter m_filter;
    bool m_includeDisabled;
};

// src: PC_PDB_2019 0x141d8b950
bool hknpBSCustomCollisionFilter::IsCollisionEnabled(CFilter a, CFilter b) const {
    const CFilter target = a.isInvalid() ? b : a;
    if (!m_includeDisabled && target.collisionDisabled())
        return false;
    const hkUint32 group = target.systemGroupBits();
    if (!group)
        return true;
    return (m_filter.systemGroupBits() ^ group)
               ? (m_layerMask & (hkUint64(1) << target.layer())) != 0
               : false;
}
}   // namespace ns_hknpBSCustomCollisionFilter_IsCollisionEnabled

// @f4 0x141d8b9c0
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_ctor {
struct Head {
    char bytes[0x18];
};

struct Interface {
    void* vtable;
};

struct Instance : public Head, public Interface {
};

extern Instance* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface* BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_ctor(Interface* object)
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = static_cast<Instance*>(object);
    return object;
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_ctor

// @f4 0x141d8b9f0
namespace ns_BSTSingletonSDMBase_ctor_bhkCollisionFilter {
// The live instance pointer this registrar updates.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

// Registers the instance behind the given subobject and returns it.
// src: reasoned name
void* BSTSingletonSDMBase_ctor_bhkCollisionFilter(void* object)
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = object != NULL ? (void*)((char*)object - 0x18) : NULL;
    return object;
}
}   // namespace ns_BSTSingletonSDMBase_ctor_bhkCollisionFilter

// @f4 0x141d8ba20
namespace ns_BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_ctor {
// Returns its argument unchanged.
void* BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_ctor(void* object)
{
    return object;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_ctor

// @f4 0x141d8ba30
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

void BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_dtor()
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = 0;
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_dtor

// @f4 0x141d8ba40
namespace ns_BSTSingletonSDMBase_dtor_bhkCollisionFilter {
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

void BSTSingletonSDMBase_dtor_bhkCollisionFilter()
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_bhkCollisionFilter

// @f4 0x141d8ba50
namespace ns_BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_dtor()
{
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_dtor

// @f4 0x141d8ba60
namespace ns_bhkCollisionFilter_dtor {
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char hkBaseObject_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

uint64_t bhkCollisionFilter_dtor(uint64_t arg1)
{
    uint64_t loopValue9_1 = arg1 + 0x7b0;
    uint32_t loopValue9_2 = 0x1f;
    for (;;) {
        loopValue9_1 = (loopValue9_1 - 8);
        BSFixedString_dtor(loopValue9_1);
        loopValue9_2 = (loopValue9_2 - 1);
        if (static_cast<int32_t>(loopValue9_2) >= 0) {
            continue;
        } else {
            loopValue9_1 = arg1 + 0x5b0;
            loopValue9_2 = 0x3f;
            uint64_t loopValue17_1 = loopValue9_1;
            uint32_t loopValue17_2 = loopValue9_2;
            for (;;) {
                loopValue17_1 = (loopValue17_1 - 8);
                BSFixedString_dtor(loopValue17_1);
                loopValue17_2 = (loopValue17_2 - 1);
                if (static_cast<int32_t>(loopValue17_2) >= 0) {
                    continue;
                } else {
                    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = 0;
                    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
                    return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
                }
            }
        }
    }
}
}   // namespace ns_bhkCollisionFilter_dtor

// @f4 0x141d8bae0
namespace ns_bhkCollisionFilter_scalar_deleting_dtor {
void bhkCollisionFilter_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCollisionFilter; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCollisionFilter(void* object, uint32_t flags) {
    bhkCollisionFilter_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 1968 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_bhkCollisionFilter_scalar_deleting_dtor
