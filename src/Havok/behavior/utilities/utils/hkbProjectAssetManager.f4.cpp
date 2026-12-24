// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141991760
namespace ns_hkbProjectAssetManager_createCharacter_hkbProjectAssetManager {
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s) throw();
extern void hkStringBuf_append(PathBuf *self, const char *s, int len) throw();
class PathBuf {
public:
  PathBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~PathBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  void append(const char *s) throw() { hkStringBuf_append(this, s, -1); }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

struct hkStringMapOperations {};
template <class Ops, class A> class hkCachedHashMap {
public:
  hkUlong getWithDefault(hkUlong key, hkUlong def) const;
  hkUlong m_mapState[3];
};
template <typename V, typename A> class hkStringMap {};

class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbAssetLoader;
class hkbCharacterStringData;
class hkbAnimationBindingSet;
class hkbWorld;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbGenerator;
class hkbProjectAssetManager;
class hkbSymbolIdMap;

struct hkbUtils {
  struct NodeBehaviorPair {
    void *m_node;
    hkbBehaviorGraph *m_behavior;
  };
};

class hkaSkeleton : public hkReferencedObject {};

class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual void vf4();
  virtual hkbRagdollInterface *clone() const;
};

class hkbProjectStringData {
public:
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

class hkbProjectData : public hkReferencedObject {
public:
  char m_pad[0x10];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
  char m_pad[0x10];
  hkaSkeleton *m_skeleton;
  void *m_ragdollToAnimationSkeletonMapper;
  void *m_animationToRagdollSkeletonMapper;
  char m_pad2[0x40 - 0x38];
  hkbCharacterData *m_data;
};

struct hkbCharacterStringDataArrays {
  char m_pad[0x80];
  hkArray<hkStringPtr> m_mirrorA;
  hkArray<hkStringPtr> m_mirrorB;
};

class hkbBehaviorGraph : public hkReferencedObject {
public:
  char m_pad[0x1ab - 0x10];
  hkBool m_isTemplate;
  hkbBehaviorGraph *cloneShallow(hkbGenerator *optionalRootGenerator);
  void initializeMirroredEventMapping(const hkStringMap<int, hkContainerHeapAllocator> &nameToIdMap,
                                      const hkArray<hkStringPtr> &mirrorStringA,
                                      const hkArray<hkStringPtr> &mirrorStringB);
};

class hkbCharacter : public hkReferencedObject {
public:
  hkbCharacter(int id);
  char m_pad0[0x78 - 0x10];
  hkRefPtr<hkbCharacterSetup> m_setup;
  hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
  hkRefPtr<hkbProjectData> m_projectData;
  char m_pad1[0xd8 - 0x90];
  void setAssetManager(hkbProjectAssetManager *assetManager);
  void setAnimationBindingSet(hkbAnimationBindingSet *animationBindingSet);
  void initializeLua();
  void setRagdollInterface(hkbRagdollInterface *ragdoll);
  hkbAnimationBindingSet *accessAnimationBindingSet();
  void setBehavior(hkbBehaviorGraph *newBehavior);
  void optimizeCapabilities();
  void allocateOutput();
  friend class hkbProjectAssetManager;

private:
  void refreshOutput();
};

class hkbContext {
public:
  hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface, hkbAttachmentManager *attachmentManager);
  ~hkbContext();
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  char m_pad[0x50];
};

class hkbWorld {
public:
  void link(hkbCharacter *character, hkbBehaviorGraph *templateBehavior);
};

class hkbBehaviorLinkingUtils {
public:
  static void linkClipBindings(const hkbCharacterStringData *stringData, hkbBehaviorGraph *rootBehavior,
                               hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink);
  static void precomputeNodeTemplates(hkbContext &context, hkbBehaviorGraph *behaviorTemplate);
};

class hkbBehaviorLoadingUtils {
public:
  static void loadClips(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *bindingSet,
                        hkbAssetLoader &assetLoader, hkbBehaviorGraph *rootBehavior, const hkaSkeleton &skeleton,
                        const char *animationPath, const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                        const hkArrayBase<const char *> *assetsToLoad,
                        hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap);
};

class hkbRagdollUtils {
public:
  static void addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface *physicsInterface, hkbCharacter *character,
                                                       unsigned short propertyKey, int *rigidBodyIndices,
                                                       int numRigidBodyIndices);
};

class hkbProjectAssetManager : public hkReferencedObject {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    hkbRagdollInterface *m_ragdollInterface;
    hkStringPtr m_projectName;
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;

  hkbCharacter *createCharacter(const char *projectName, const char *characterName, const char *behaviorName,
                                hkbWorld *world, int characterId,
                                const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                const hkStringMap<int, hkContainerHeapAllocator> *eventNameToIdMap,
                                const hkArrayBase<const char *> *assetsToLoad,
                                hkbAnimationBindingSet *animationBindingSet);

private:
  AnimationBindingSetInfo *accessAnimationBindingSetInfo(hkbAnimationBindingSet *animationBindingSet,
                                                         CharacterInfo *characterInfo);
  void unlinkBehavior(hkbBehaviorGraph *rootBehaviorTemplate);

  Map m_projectDatas;
  Map m_behaviorGraphs;
  Map m_characterInfos;
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
  hkbAssetLoader *m_behaviorAssetLoader;
  hkbPhysicsInterface *m_physicsInterface;
  hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;
  hkInt8 m_managementMode;
};

// src: PC_PDB_2019 0x141991760
hkbCharacter *hkbProjectAssetManager::createCharacter(
    const char *projectName, const char *characterName, const char *behaviorName, hkbWorld *world, int characterId,
    const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
    const hkStringMap<int, hkContainerHeapAllocator> *eventNameToIdMap,
    const hkArrayBase<const char *> *assetsToLoad, hkbAnimationBindingSet *animationBindingSet) {
  CharacterInfo *characterInfo = (CharacterInfo *)m_characterInfos.getWithDefault((hkUlong)characterName, 0);
  if (!characterInfo) return 0;
  hkbProjectData *projectData = (hkbProjectData *)m_projectDatas.getWithDefault((hkUlong)projectName, 0);
  hkbCharacterSetup *setup = characterInfo->m_characterSetup;
  hkbCharacterData *characterData = setup->m_data;
  hkbBehaviorGraph *behavior = (hkbBehaviorGraph *)m_behaviorGraphs.getWithDefault((hkUlong)behaviorName, 0);
  hkaSkeleton *skeleton = setup->m_skeleton;
  if (!projectData || !characterData || !behavior || !skeleton) return 0;

  hkbCharacter *character = new hkbCharacter(characterId);
  character->m_setup = setup;
  character->refreshOutput();
  character->m_projectData = projectData;
  character->setAssetManager(this);
  character->setAnimationBindingSet(animationBindingSet);
  character->initializeLua();

  if (characterInfo->m_ragdollInterface && m_physicsInterface && setup->m_animationToRagdollSkeletonMapper &&
      setup->m_ragdollToAnimationSkeletonMapper) {
    hkbRagdollInterface *ragdoll = characterInfo->m_ragdollInterface->clone();
    character->setRagdollInterface(ragdoll);
    ragdoll->removeReference();
    hkbRagdollUtils::addCharacterPropertyToRagdollRigidBodies(m_physicsInterface, character, 0x1400, 0, 0);
  }

  hkbAnimationBindingSet *bindingSet = character->accessAnimationBindingSet();
  hkbCharacterStringData *stringData = characterData->m_stringData;
  if (m_managementMode == 1) {
    hkArray<hkbUtils::NodeBehaviorPair> clipsFailingToLink;
    hkbBehaviorLinkingUtils::linkClipBindings(stringData, behavior, clipsFailingToLink);
  } else {
    hkbProjectStringData *stringDataP = projectData->m_stringData;
    PathBuf path(stringDataP->m_rootPath.cString());
    path.append(stringDataP->m_animationPath.cString());
    hkbBehaviorLoadingUtils::loadClips(stringData, bindingSet, *m_behaviorAssetLoader, behavior, *skeleton,
                                       path.cString(), annotationToEventIdMap, assetsToLoad,
                                       &m_animationAssetsToLoadCountMap);
  }

  AnimationBindingSetInfo *info = accessAnimationBindingSetInfo(bindingSet, characterInfo);
  info->m_characters.pushBack(character);

  bool linked = false;
  if (world) {
    unlinkBehavior(behavior);
    if (!behavior->m_isTemplate) {
      world->link(character, behavior);
      linked = true;
    }
  }
  if (!linked) {
    hkbContext context(character, 0, 0);
    context.m_rootBehavior = behavior;
    hkbBehaviorLinkingUtils::precomputeNodeTemplates(context, behavior);
  }
  hkbBehaviorGraph *clone = behavior->cloneShallow(0);
  character->setBehavior(clone);
  clone->removeReference();

  if (eventNameToIdMap) {
    hkbCharacterStringDataArrays *s = (hkbCharacterStringDataArrays *)character->m_setup->m_data->m_stringData;
    character->m_behaviorGraph->initializeMirroredEventMapping(*eventNameToIdMap, s->m_mirrorA, s->m_mirrorB);
  }
  character->optimizeCapabilities();
  character->allocateOutput();
  return character;
}
}   // namespace ns_hkbProjectAssetManager_createCharacter_hkbProjectAssetManager

// @f4 0x1419927b0
namespace ns_hkbProjectAssetManager_getFullNormalizedPath {
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s);
extern void hkStringBuf_pathNormalize(PathBuf *self);
class PathBuf {
public:
    PathBuf(const char *s) { hkStringBuf_ctor_char(this, s); }
    ~PathBuf() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
    }
    void pathNormalize() { hkStringBuf_pathNormalize(this); }
    const char *cString() const { return m_data; }
    char *m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_inplace[128];
};

class hkbProjectAssetManager {
public:
    static void getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath);
    static bool isPathAbsolute(const char* filePath);
};

// src: PC_PDB_2019 0x1419927b0
void hkbProjectAssetManager::getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath)
{
    if (!rootPath)
    {
        fullPath = fileName;
    }
    else if (!fileName)
    {
        fullPath = rootPath;
    }
    else if (isPathAbsolute(fileName))
    {
        fullPath = fileName;
    }
    else
    {
        PathBuf file(fileName);
        fullPath = rootPath;
        fullPath.pathNormalize();
        file.pathNormalize();
        if (fullPath.getLength() == 0)
        {
            fullPath = ".";
        }
        char last = fullPath.cString()[fullPath.getLength() - 1];
        if (last != 0x2f && last != 0x5c)
        {
            fullPath += "\\";
        }
        fullPath += file.cString();
    }
    fullPath.pathNormalize();
}
}   // namespace ns_hkbProjectAssetManager_getFullNormalizedPath

// @f4 0x1419928c0
namespace ns_hkbProjectAssetManager_isPathAbsolute {
extern const char string_1448[];
extern const char string_1358[];
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s);
extern unsigned int hkStringBuf_startsWith(const PathBuf *self, const char *s);
class PathBuf {
public:
  PathBuf(const char *s) { hkStringBuf_ctor_char(this, s); }
  ~PathBuf() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  unsigned int startsWith(const char *s) const { return hkStringBuf_startsWith(this, s); }
  int getLength() const { return m_size - 1; }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};
// src: PC_PDB_2019 0x1419928c0
bool hkbProjectAssetManager_isPathAbsolute(const char *path) {
  PathBuf buf(path);
  bool result;
  if (buf.getLength() == 0) {
    result = false;
  } else {
    result = buf.cString()[1] == 0x3a;
    bool rooted = buf.startsWith(string_1448) || buf.startsWith(string_1358);
    if (result || rooted) result = true;
  }
  return result;
}
}   // namespace ns_hkbProjectAssetManager_isPathAbsolute

// @f4 0x141992b60
namespace ns_hkbProjectAssetManager_loadOrUnloadAnimationsInternal {
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s) throw();
extern void hkStringBuf_append(PathBuf *self, const char *s, int len) throw();
class PathBuf {
public:
  PathBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~PathBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  void append(const char *s) throw() { hkStringBuf_append(this, s, -1); }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

template <class T>
struct hkLocalArray : hkArray<T> {
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class hkbCharacterStringData;
class hkbAssetLoader;
class hkaSkeleton;
class hkbProjectData;
class hkbCharacter;
class hkbSymbolIdMap;
template <typename V, typename A> class hkStringMap {};

class hkbBehaviorGraph {
public:
  void clearAllJobs();
};

class hkbAnimationBindingSet {
public:
  char m_pad[0x10];
  hkArray<void *> m_bindings;
};

struct hkbProjectStringData {
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

class hkbProjectData {
public:
  char m_pad[0x20];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

class hkbCharacterSetup {
public:
  char m_pad[0x20];
  hkaSkeleton *m_skeleton;
  char m_pad2[0x38 - 0x28];
  hkbAnimationBindingSet *m_animationBindingSet;
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};

class hkbBehaviorLinkingUtils {
public:
  static void initAnimationBindingSet(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs) throw();
  static void reactivateClips(const hkArrayBase<hkbCharacter *> &characters,
                              const hkArrayBase<hkBool> &bindingIndicesUpdated) throw();
};

class hkbBehaviorLoadingUtils {
public:
  static hkBool loadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                               hkbAssetLoader &assetLoader, const hkaSkeleton &skeleton, const char *animationPath,
                               const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                               const hkArrayBase<const char *> *assetsToLoad,
                               hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                               hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated) throw();
  static hkBool unloadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                                 hkbAssetLoader &assetLoader, const char *animationPath,
                                 const hkArrayBase<const char *> *assetsToUnload,
                                 hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                                 hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated) throw();
};

class hkbProjectAssetManager {
public:
  struct CharacterInfo {
    void *m_characterSetup;
    void *m_ragdollInterface;
    hkStringPtr m_projectName;
  };

  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };

  void loadOrUnloadAnimationsInternal(hkBool loadAssets, const hkbProjectData *projectData,
                                      const hkbCharacterSetup *characterSetup,
                                      hkbAnimationBindingSet *animationBindingSet,
                                      const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
                                      const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                      const hkArrayBase<hkbCharacter *> *charactersToReactivate);

private:
  AnimationBindingSetInfo *getAnimationBindingSetInfo(hkbAnimationBindingSet *animationBindingSet) throw();

  char m_pad[0x10];
  char m_projectDatas[0x18];
  char m_behaviorGraphs[0x18];
  char m_characterInfos[0x18];
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
  hkbAssetLoader *m_behaviorAssetLoader;
  void *m_physicsInterface;
  hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;
  hkInt8 m_managementMode;
};

// src: PC_PDB_2019 0x141992b60
void hkbProjectAssetManager::loadOrUnloadAnimationsInternal(
    hkBool loadAssets, const hkbProjectData *projectData, const hkbCharacterSetup *characterSetup,
    hkbAnimationBindingSet *animationBindingSet, const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
    const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
    const hkArrayBase<hkbCharacter *> *charactersToReactivate) {
  if (!projectData || !characterSetup || !animationBindingSet) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "Invalid function input.";
    if (hkError::messageError(0x66107571, text, "Utils\\hkbProjectAssetManager.cpp", 0x369))
      __debugbreak();
    return;
  }
  AnimationBindingSetInfo *info = getAnimationBindingSetInfo(animationBindingSet);
  if (!info || (info->m_characters.getSize() == 0 && !m_managementMode))
    return;
  const hkbProjectStringData *projectStringData = projectData->m_stringData;
  PathBuf path(projectStringData->m_rootPath.cString());
  path.append(projectStringData->m_animationPath.cString());
  const hkbCharacterStringData *stringData = characterSetup->m_data->m_stringData;
  hkLocalArray<hkBool> bindingIndicesUpdated(animationBindingSet->m_bindings.getSize());
  hkBool bindingsUpdated;
  if (loadAssets) {
    hkbBehaviorLinkingUtils::initAnimationBindingSet(stringData, animationBindingSet);
    const hkaSkeleton &skeleton = *characterSetup->m_skeleton;
    bindingsUpdated = hkbBehaviorLoadingUtils::loadAnimations(
        stringData, animationBindingSet, *m_behaviorAssetLoader, skeleton, path.cString(),
        annotationToEventIdMap, animationAssetsToLoadOrUnload, &m_animationAssetsToLoadCountMap,
        &bindingIndicesUpdated);
  } else {
    bindingsUpdated = hkbBehaviorLoadingUtils::unloadAnimations(
        stringData, animationBindingSet, *m_behaviorAssetLoader, path.cString(), animationAssetsToLoadOrUnload,
        &m_animationAssetsToLoadCountMap, &bindingIndicesUpdated);
  }
  if (bindingsUpdated) {
    hkbBehaviorLinkingUtils::reactivateClips(charactersToReactivate ? *charactersToReactivate : info->m_characters,
                                             bindingIndicesUpdated);
    for (int i = 0; i < info->m_characters.getSize(); i++) {
      hkbBehaviorGraph *behaviorGraph = info->m_characters[i]->m_behaviorGraph;
      if (behaviorGraph)
        behaviorGraph->clearAllJobs();
    }
  }
}
}   // namespace ns_hkbProjectAssetManager_loadOrUnloadAnimationsInternal
