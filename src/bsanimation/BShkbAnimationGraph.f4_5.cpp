// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x141626c80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_BShkbAnimationGraph_AddRagdollToPhysicsWorldImpl {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId {
  int value;
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbCharacter;
class hkbContext {
public:
  hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *);
  ~hkbContext();
  hkbPhysicsInterface *getPhysicsInterface() const;
  void *contextData[12];
};
class hkaSkeleton;
class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual bool isInWorld() const = 0;
  virtual hkbRagdollInterface *clone() const = 0;
  virtual void scaleBy(float) = 0;
  virtual hkReferencedObject *getRigidBodyOfBone(int) const = 0;
  virtual hkReferencedObject *getConstraintOfBone(int) const = 0;
  virtual void updateConstraints() = 0;
  virtual const hkaSkeleton *getSkeleton() const = 0;
  virtual void setSkeleton(hkaSkeleton *) = 0;
  virtual void getPoseWorldSpace(hkQsTransformf *) const = 0;
  virtual void setPoseWorldSpace(const hkQsTransformf *) = 0;
  virtual void addToWorld(hkbPhysicsInterface *) const = 0;
  virtual void removeFromWorld() const = 0;
  virtual bool isRigidBodyDisabled(hkReferencedObject *) const = 0;
  virtual void setRigidBodyDisabled(hkReferencedObject *, bool) = 0;
  virtual bool isAnyRigidBodyDisabled() const = 0;
  virtual bool isBoneDisabled(int) const = 0;
  virtual hkResult addRagdollToWorld(hkbPhysicsInterface *) = 0;
};
class hknpRagdoll {
public:
  char systemData[0x20];
  hkArray<hknpBodyId> m_bodyIds;
};
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
  char interfaceData[8];
  hknpRagdoll *m_ragdoll;

  void setAddedToWorld(bool);
};
class hkbCharacter {
public:
  char characterData[0x48];
  hkbRagdollInterface *m_ragdollInterface;
  char behaviorState[0x88];
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
  };
  struct Tracks {
    int masterHeader[4];
    TrackHeader headers[3];
  };
  Tracks *m_tracks;
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  hkTransformf m_transform;
  char bodyState[0x50];
};
class ScopedReadAccess {
  hknpThreadSafetyCheck *check;

public:
  ScopedReadAccess(hknpThreadSafetyCheck &checker) : check(&checker) {
    check->acquireReadAccess();
  }
  ~ScopedReadAccess() { check->releaseReadAccess(); }
};
class hknpWorld {
public:
  char worldHeader[0x20];
  hknpBody *m_bodies;
  char worldData[0x690 - 0x28];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  void getBodyVelocity(hknpBodyId, hkVector4f &, hkVector4f &) const;
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ScopedReadAccess reader(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[id.value];

    return body;
  }
  __forceinline const hkTransformf &getBodyTransform(hknpBodyId id) {
    ScopedReadAccess reader(m_threadSafetyCheck);
    const hkTransformf &transform = getBody(id).m_transform;

    return transform;
  }
};
namespace hknpActivationBehavior {
enum Enum { ACTIVATE = 1 };
}
class hknpBSWorld : public hknpWorld {
public:
  void setBodyTransform(hknpBodyId, const hkTransformf &,
                        hknpActivationBehavior::Enum);
  void setBodyVelocity(hknpBodyId, const hkVector4f &, const hkVector4f &);
};

class bhkWorld {
public:
  char headerData[0x30];
  hkbPhysicsInterface *spBehaviorInterface;
  char worldLockData[0x28];
  hknpBSWorld *spWorldNP;
  bool IsBodyAdded(hknpBodyId) const;
};
namespace BSRagdollUtils {
hkbnpRagdollInterface *GetNPRagdollInterface(hkbRagdollInterface *);
}
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->spWorldNP : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class BSIRagdollDriver {
public:
  virtual ~BSIRagdollDriver();
  virtual bool HasRagdollImpl() const = 0;
  virtual bool GetWroteTransformToCharacterImpl() const = 0;
  virtual bool AddRagdollToPhysicsWorldImpl() = 0;
  virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;
  virtual void SetPhysicsWorldImpl(bhkWorld *) = 0;
  virtual void ResetRagdollImpl() = 0;
  virtual void InitRagdollImpl() = 0;
};
class BShkbAnimationGraph : public BSIRagdollDriver {
  bool AddRagdollToPhysicsWorldImpl();
  void InitRagdollImpl();
  void ResetGeneratingInternals();
  char eventSources[0x1c0];
  hkbCharacter CharacterInstance;
  char animationData[0x390 - 0x2a0];
  hkbGeneratorOutput *pOutput;
  char generationState[0x20];
  bhkWorld *pPhysicsWorld;
};
struct BodyState {
  hkTransformf transform;
  hkVector4f linearVelocity, angularVelocity;
};

// src: PC_PDB_2019 0x141626c80
bool BShkbAnimationGraph::AddRagdollToPhysicsWorldImpl() {
  hkbnpRagdollInterface *ragdoll = BSRagdollUtils::GetNPRagdollInterface(
      CharacterInstance.m_ragdollInterface);
  if (pPhysicsWorld && ragdoll) {
    ResetGeneratingInternals();
    pOutput->m_tracks->headers[2].m_numData = 0;
    pOutput->m_tracks->headers[2].m_onFraction = 1.0f;
    hknpBSWorld *world = pPhysicsWorld->spWorldNP;
    WorldLock lock(pPhysicsWorld);
    if (!ragdoll->isInWorld()) {
      const hkArray<hknpBodyId> &bodies = ragdoll->m_ragdoll->m_bodyIds;
      int count = bodies.getSize();
      BodyState *saved = hkAllocateStack<BodyState>(count);
      bool added = false;
      int index = 0;
      BodyState *nextState = saved;
      for (const hknpBodyId *it = bodies.begin(), *end = bodies.end();
           it != end; ++it) {
        hknpBodyId id = *it;
        world->getBodyVelocity(id, saved[index].linearVelocity,
                               saved[index].angularVelocity);
        const hkTransformf &trans = world->getBodyTransform(id);
        nextState->transform.setRotation(trans.getRotation());
        nextState->transform.setTranslation(trans.getTranslation());
        ++nextState;
        ++index;
        added = added || pPhysicsWorld->IsBodyAdded(id);
      }
      InitRagdollImpl();
      index = 0;
      for (const hknpBodyId *it = bodies.begin(), *end = bodies.end();
           it != end; ++it) {
        hknpBodyId id = *it;
        const BodyState &state = saved[index];
        world->setBodyVelocity(id, state.linearVelocity, state.angularVelocity);
        world->setBodyTransform(id, state.transform,
                                hknpActivationBehavior::ACTIVATE);
        ++index;
      }
      if (!added) {
        hkbContext context(
            &CharacterInstance,
            pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
        hkbRagdollInterface *iface = CharacterInstance.m_ragdollInterface;
        hkbPhysicsInterface *physics = context.getPhysicsInterface();
        iface->addRagdollToWorld(physics);
      } else
        ragdoll->setAddedToWorld(true);
      hkDeallocateStack(saved, count);
    }
  }
  return ragdoll && ragdoll->isInWorld();
}
}   // namespace ns_BShkbAnimationGraph_AddRagdollToPhysicsWorldImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141628a00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_ReplaceRagdoll {
#define HK_DISABLE_MATH_CONSTRUCTORS

class ScrapHeap;
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph(void *self, void *apTable, unsigned auiHashValue, const short &aKey, const short &aValue,
                          void *arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph(void *self);
// The folded no-op visitor gets the two short fields of each occupied entry by reference.
extern void BSTScatterTableKernel_NoOpFunctor_short_short_BShkbAnimationGraph(const short &key, const short &value);

static __forceinline unsigned HashOf(short key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, (unsigned short)key, 0);
    return hash;
}
struct ScrapTable {
    struct Entry {
        short key, value;
        Entry *next;
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    ScrapHeap *heap;
    Entry *entries;

    // The constructor receives the table subobject following the map header.
    explicit ScrapTable(unsigned count);
    __forceinline ~ScrapTable() {
        if (entries) {
            Entry *entry = entries;
            for (unsigned left = capacity; left; ++entry) {
                --left;
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_short_short_BShkbAnimationGraph(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            ScrapHeap_Deallocate(heap, entries);
        }
    }
    __forceinline void SetAt(const short &key, const short &value) {
        unsigned hash = HashOf(key);
        struct NoOpPreviousValueFunctor {
        } handler;
        while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph(this, entries, hash, key, value, &handler))
            BSTScatterTableBase_Rehash_BShkbAnimationGraph(this);
    }
    __forceinline void Remap(short &bone) const {
        unsigned hash = HashOf(bone);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                Entry *end = sentinel;
                do {
                    if (entry->key == bone) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        bool ok = found != 0;
        Entry *result = 0;
        if (ok)
            result = found;
        if (ok)
            bone = result->value;
    }
};

template <class K, class V> class BSTScrapHashMap {
  public:
    void *allocator;
    ScrapTable table;
    explicit BSTScrapHashMap(unsigned count) : table(count) {}
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
  public:
    char RagdollSkeletonRemapper[48];
    explicit hkbnpRagdollSkeletonRemapData(const BSTScrapHashMap<short, short> &remap);
};
class hkbnpRagdollScaledSkeleton : public hkReferencedObject {
  public:
    float fScale;
    explicit hkbnpRagdollScaledSkeleton(float scale);
};
class hkaSkeleton : public hkReferencedObject {
  public:
    const char *m_name;
    hkArray<short> m_parentIndices;
    char m_bones[16];
    hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonMapperData {
  public:
    struct SimpleMapping {
        short m_boneA, m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
    struct ChainMapping {
        short m_startBoneA, m_endBoneA, m_startBoneB, m_endBoneB;
        hkQsTransformf m_startAFromBTransform, m_endAFromBTransform;
    };
    hkRefPtr<const hkaSkeleton> m_skeletonA, m_skeletonB;
    hkArray<short> m_partitionMap;
    char m_simpleMappingPartitionRanges[16], m_chainMappingPartitionRanges[16];
    hkArray<SimpleMapping> m_simpleMappings;
    hkArray<ChainMapping> m_chainMappings;
    hkArray<short> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    bool m_keepUnmappedLocal;
    int m_mappingType;
};
class hkaSkeletonMapper : public hkReferencedObject {
  public:
    hkaSkeletonMapperData m_mapping;
    explicit hkaSkeletonMapper(const hkaSkeletonMapperData &mapping);
};
class hkbCharacterSetup : public hkReferencedObject {
  public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper, m_animationToRagdollSkeletonMapper;
};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbCharacter : public hkReferencedObject {
  public:
    hkArray<hkbCharacter *> m_nearbyCharacters;
    hkUint64 m_userData;
    short m_currentLod, m_numTracksInLod;
    void *m_generatorOutput;
    const char *m_name;
    void *m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    void *m_characterControllerDriver, *m_footIkDriver, *m_handIkDriver, *m_dockingDriver, *m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};
struct hknpBodyId {
    int value;
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    char shapeAndMotion[72];
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
class ScopedReadAccess {
    hknpThreadSafetyCheck &check;

  public:
    explicit ScopedReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ScopedReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
  public:
    char worldHeader[32];
    hknpBody *m_bodies;
    char worldState[0x690 - 40];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline const hknpBody &getBody(hknpBodyId id) {
        ScopedReadAccess read(m_threadSafetyCheck);
        const hknpBody &body = m_bodies[id.value];
        return body;
    }
};
class hknpPhysicsSystemData : public hkReferencedObject {
  public:
    char m_materials[16], m_motionProperties[16], m_motionCinfos[16], m_bodyCinfos[16], m_constraintCinfos[16];
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
};
class hknpPhysicsSystem : public hkReferencedObject {
  public:
    hknpPhysicsSystemData *m_data;
    hknpWorld *m_world;
    hkArray<hknpBodyId> m_bodyIds;
};
class hknpRagdoll : public hknpPhysicsSystem {};
class hkbnpRagdollInterface : public hkbRagdollInterface {
  public:
    void *m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    void setRigidBodyDisabled(hknpBodyId bodyId, bool abDisabled);
};
class bhkPhysicsSystem {
  public:
    char objectState[16];
    hknpPhysicsSystemData *spSystemData;
    hknpPhysicsSystem *spSystemInstance;
    hknpPhysicsSystemData *AccessSystemData();
    __forceinline bool HasObject(const hkClass &type) {
        bool found = false;
        auto &objects = AccessSystemData()->m_referencedObjects;
        for (int i = 0; i < objects.getSize() && !found; ++i) {
            const hkReferencedObject *object = objects[i];
            if (object && object->getClassType() == &type)
                found = true;
        }
        return found;
    }
    bool IsSameInstance(hknpPhysicsSystem *apSystemInstance) const;
};
class bhkRagdollSystem : public bhkPhysicsSystem {
  public:
    const hkaSkeleton *GetSkeleton() const;
    hkbnpRagdollInterface *CreateRagdollInterface() const;
};
class bhkNPCollisionObject {
  public:
    struct VTable {
        void *baseMethods[25];
        bhkNPCollisionObject *(*AsNPCollisionObject)(bhkNPCollisionObject *);
    } *vfptr;
    void *ownerState[2];
    unsigned short m_uFlags;
    bhkPhysicsSystem *spSystem;
};
class NiNode;
class NiAVObject {
  public:
    struct VTable {
        void *baseMethods[4];
        NiNode *(*AsNode)(NiAVObject *);
    } *vfptr;
    char objectAndTransforms[0xf8];
    bhkNPCollisionObject *m_spCollisionObject;
    char flagsAndUserData[24];
};
class NiNode : public NiAVObject {
  public:
    struct Children {
        void *vfptr;
        NiAVObject **data;
        unsigned short capacity, size;
    } m_kChildren;
};
class BSFlattenedBoneRef {
  public:
    NiAVObject *spBaseObj;
    int iBone;
};
struct FindSystem {
    bhkRagdollSystem *&result;
};
struct FindBone {
    bhkRagdollSystem *system;
    NiAVObject *object;
    unsigned &index;
};
struct MarkRagdoll {
    bhkRagdollSystem *system;
};
extern int BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(NiAVObject *root, FindSystem &visit);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f(NiAVObject *root, FindBone &visit);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(NiAVObject *root, MarkRagdoll &visit);
extern void SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(hkbCharacter &arCharacter, hkbRagdollInterface *apInterface);
extern hkbnpRagdollInterface *BSRagdollUtils_GetNPRagdollInterface(hkbRagdollInterface *apRagdollInterface);
extern void hkaSampleAndCombineUtils_scaleTranslations(float scaleR, hkQsTransformf *poseInOut, int numTransforms);
extern void hkReferencedObject_removeReference(const hkReferencedObject *self);
extern bool bDriveRagdollWithGraphS_uValue_str;
extern const hkClass hkbnpSerializedRagdollInterfaceClass_sInstance, hkbnpRagdollSkeletonRemapDataClass_sInstance, hkbnpRagdollScaledSkeletonClass_sInstance;
extern const float fHk2BSScaleSC_BShkbAnimationGraph;

namespace {
// src: PC_PDB_2019 0x141628a00
bool ReplaceRagdoll(hkbCharacter &arCharacterInstance, NiAVObject &arRoot,
                    const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> &arBoneMappingA) {
    bool replaced = false;
    if (bDriveRagdollWithGraphS_uValue_str && arCharacterInstance.m_setup && arCharacterInstance.m_ragdollInterface &&
        arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper &&
        arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper) {
        bhkRagdollSystem *pragdollSystem = 0;
        FindSystem find = {pragdollSystem};
        BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(&arRoot, find);
        if (pragdollSystem) {
            if (pragdollSystem->spSystemInstance) {
                if (arCharacterInstance.m_ragdollInterface->getClassType() == &hkbnpSerializedRagdollInterfaceClass_sInstance) {
                    const hkaSkeletonMapper *mapper =
                        arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper;
                    bool valid = true;
                    BSTScrapHashMap<short, short> ragdollSkeletonRemap(
                        mapper->m_mapping.m_simpleMappings.getSize());
                    ScrapTable &table = ragdollSkeletonRemap.table;
                    for (const auto &mapping : mapper->m_mapping.m_simpleMappings) {
                        const BSFlattenedBoneRef *bones =
                            static_cast<const BSFlattenedBoneRef *>(arBoneMappingA.data);
                        unsigned index = mapping.m_boneB;
                        if (bones[index].iBone < 0 && bones[index].spBaseObj &&
                            bones[index].spBaseObj->m_spCollisionObject) {
                            unsigned uiBoneIdxAV = ~0u;
                            FindBone lookup = {pragdollSystem, bones[index].spBaseObj, uiBoneIdxAV};
                            BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f(&arRoot, lookup);
                            if (uiBoneIdxAV != ~0u) {
                                if (mapping.m_boneA != (short)uiBoneIdxAV)
                                    table.SetAt(mapping.m_boneA, (short)uiBoneIdxAV);
                            } else {
                                valid = false;
                            }
                        } else {
                            valid = false;
                        }
                    }
                    if (!valid) {
                        SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(arCharacterInstance, 0);
                    } else {
                        if (table.capacity - table.freeCount > 0) {
                            if (!pragdollSystem->HasObject(hkbnpRagdollSkeletonRemapDataClass_sInstance)) {
                                auto *data = new hkbnpRagdollSkeletonRemapData(ragdollSkeletonRemap);
                                pragdollSystem->AccessSystemData()->m_referencedObjects.pushBack(data);
                                hkReferencedObject_removeReference(data);
                            }
                            auto *toAnimation = new hkaSkeletonMapper(mapper->m_mapping);
                            toAnimation->m_mapping.m_skeletonA = pragdollSystem->GetSkeleton();
                            for (auto &mapping : toAnimation->m_mapping.m_simpleMappings)
                                table.Remap(mapping.m_boneA);
                            for (auto &chain : toAnimation->m_mapping.m_chainMappings) {
                                table.Remap(chain.m_startBoneA);
                                table.Remap(chain.m_endBoneA);
                            }
                            arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper
                                .setAndDontIncrementRefCount(toAnimation);
                            auto *toRagdoll = new hkaSkeletonMapper(
                                arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper->m_mapping);
                            toRagdoll->m_mapping.m_skeletonB = pragdollSystem->GetSkeleton();
                            for (auto &mapping : toRagdoll->m_mapping.m_simpleMappings)
                                table.Remap(mapping.m_boneB);
                            for (auto &chain : toRagdoll->m_mapping.m_chainMappings) {
                                table.Remap(chain.m_startBoneB);
                                table.Remap(chain.m_endBoneB);
                            }
                            arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper
                                .setAndDontIncrementRefCount(toRagdoll);
                        }
                        if (!pragdollSystem->HasObject(hkbnpRagdollScaledSkeletonClass_sInstance)) {
                            auto *scaled = new hkbnpRagdollScaledSkeleton(fHk2BSScaleSC_BShkbAnimationGraph);
                            pragdollSystem->AccessSystemData()->m_referencedObjects.pushBack(scaled);
                            scaled->removeReference();
                            const hkaSkeleton *skeleton = pragdollSystem->GetSkeleton();
                            hkaSampleAndCombineUtils_scaleTranslations(fHk2BSScaleSC_BShkbAnimationGraph,
                                          const_cast<hkQsTransformf *>(skeleton->m_referencePose.begin()),
                                          skeleton->m_referencePose.getSize());
                        }
                        auto *replacement = pragdollSystem->CreateRagdollInterface();
                        SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(arCharacterInstance, replacement);
                        replacement->removeReference();
                    }
                } else {
                    auto *current = BSRagdollUtils_GetNPRagdollInterface(arCharacterInstance.m_ragdollInterface);
                    if (current && !pragdollSystem->IsSameInstance(current->m_ragdoll)) {
                        auto *replacement = pragdollSystem->CreateRagdollInterface();
                        SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(arCharacterInstance, replacement);
                        hkReferencedObject_removeReference(replacement);
                    }
                }
                if (arCharacterInstance.m_ragdollInterface) {
                    auto *current = BSRagdollUtils_GetNPRagdollInterface(arCharacterInstance.m_ragdollInterface);
                    hknpRagdoll *ragdoll = current->m_ragdoll;
                    hknpWorld *world = ragdoll->m_world;
                    for (hknpBodyId id : ragdoll->m_bodyIds) {
                        const hknpBody &body = world->getBody(id);
                        current->setRigidBodyDisabled(id, (body.m_collisionFilterInfo & 0x4000) != 0);
                    }
                    MarkRagdoll mark = {pragdollSystem};
                    unsigned i = 0;
                    int result = 0;
                    NiAVObject *object = &arRoot;
                    if (object) {
                        auto *collision = object->m_spCollisionObject;
                        if (collision && collision->vfptr->AsNPCollisionObject(collision) &&
                            collision->spSystem == mark.system)
                            collision->m_uFlags |= 0x400;
                        NiNode *node = object->vfptr->AsNode(object);
                        if (node) {
                            unsigned count = node->m_kChildren.size;
                            for (; i < count && result != 1; ++i) {
                                NiAVObject *child = node->m_kChildren.data[i];
                                result = BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(child, mark);
                            }
                        }
                    }
                }
            }
        } else {
            SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(arCharacterInstance, 0);
        }
        replaced = true;
    } else if (arCharacterInstance.m_ragdollInterface &&
               !arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper)
        SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(arCharacterInstance, 0);
    return replaced;
}
}
}   // namespace ns_ReplaceRagdoll
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
