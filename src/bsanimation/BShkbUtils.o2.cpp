// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <string.h>
#include <new>

// @f4 0x141702da0
namespace ns_BShkbUtils_LoadBehaviorProject {
class hkbCharacterStringData {
public:
  char namesAndPaths[0xb8];
  hkStringPtr m_behaviorFilename;
};
class hkbCharacterData {
public:
  char characterData[0xb0];
  hkbCharacterStringData *m_stringData;
};
class hkbCharacterSetup {
public:
  char setup[0x40];
  hkbCharacterData *m_data;
};
class hkbProjectStringData;
class hkbProjectData : public hkReferencedObject {
public:
  char projectSettings[0x10];
  hkbProjectStringData *m_stringData;
};
class hkbCharacter {
public:
  char characterState[0x78];
  hkbCharacterSetup *m_setup;
  void *m_behavior;
  hkRefPtr<hkbProjectData> m_projectData;
};
class hkbBehaviorGraph;
struct LoadedBehavior;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, int N> class BSTObjectArena;
class BSAnimationDBData;
namespace BShkbHkxDB {
struct DBTraits;
}
namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs;
};
template <class T, class Args> class Entry;
template <class E, class DB> class RHandleType {
public:
  E *entry;
};
} // namespace BSResource
typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<
    BSAnimationDBData *,
    BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs>
    AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, AnimationDB> AnimationHandle;
typedef BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>
    BehaviorArena;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *) throw();
extern void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(void *, void *) throw();
extern void BSResource_Replicate_BShkbUtils(AnimationHandle &, const AnimationHandle &) throw();
struct PendingReleaseQueue {
  void *slots[3];
};
struct AnimationDatabase {
  char cacheData[0x22700];
  struct BucketQueue {
    PendingReleaseQueue queues[32];
    volatile unsigned step;
    void Push(void *entry, unsigned delay) {
      delay += step;
      delay &= 31;
      BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&queues[delay], entry);
    }
  } releaseQueue;
};
extern AnimationDatabase *BSTSingletonSDMBase_pinstanceS;

class BSResourceAssetLoader;
extern void BSResourceAssetLoader_ctor_bool(BSResourceAssetLoader *, bool) throw();
extern void BSResourceAssetLoader_dtor(BSResourceAssetLoader *) throw();
class BSResourceAssetLoader {
public:
  struct Vtable {
    void *baseMethods[4];
    hkbProjectData *(*loadAsset)(BSResourceAssetLoader *, const char *,
                                 const char *, const hkClass &);
  } *methods;
  char loadedAssets[0x50];
  struct LoadedAsset {
    void *object;
    AnimationHandle handle;
  } *project;
  char storage[0x18];

  explicit BSResourceAssetLoader(bool populate) throw() {
    BSResourceAssetLoader_ctor_bool(this, populate);
  }
  void GetProjectHandle(AnimationHandle &dest) {
    if (project)
      BSResource_Replicate_BShkbUtils(dest, project->handle);
    else if (dest.entry) {
      AnimationEntry *released = dest.entry;
      dest.entry = 0;
      AnimationDatabase *db = BSTSingletonSDMBase_pinstanceS;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
        db->releaseQueue.Push(released, 31);
    }
  }
};
extern const hkClass hkbProjectDataClass_2;
template <unsigned N> class BSStaticStringT {
  char buffer[N];
  const char *pString;
  unsigned short length, maxLength;

public:
  BSStaticStringT() : pString(0), length(0), maxLength(0) {}
  const char *c_str() const { return pString ? pString : ""; }
};
extern void LoadCharacterData_char_hkbProjectData_hkbCharacter_BSResourceAssetLoader(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
extern hkbBehaviorGraph *LoadBehaviorHelper_BShkbUtils(const char *, const char *,
                                       BSResourceAssetLoader &,
                                       BehaviorArena &) throw();
extern bool LoadRig_char_hkbProjectData_hkbCharacter_hkbAssetLoader(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
namespace FilePathUtilities {
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
}
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, char const *) throw();
extern BSFixedString &BSFixedString_operator_assign_BSFixedString_2(BSFixedString *, BSFixedString &&) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
namespace BShkbUtils {
// src: PC_PDB_2019 0x141702da0
bool LoadBehaviorProject(const char *apProjectPath,
                         const char *apProjectFilename,
                         hkbCharacter &arhkbCharacter,
                         AnimationHandle &arProjectHandle,
                         BSFixedString &arProjectName,
                         BehaviorArena &arUniqueGraphA) {
  BSResourceAssetLoader bsraloader(true);
  hkbProjectData *project = bsraloader.methods->loadAsset(
      &bsraloader, apProjectPath, apProjectFilename, hkbProjectDataClass_2);
  bsraloader.GetProjectHandle(arProjectHandle);
  bool success = false;
  if (project && project->m_stringData) {
    arhkbCharacter.m_projectData = project;
    project->removeReference();
    LoadCharacterData_char_hkbProjectData_hkbCharacter_BSResourceAssetLoader(apProjectPath, *project, arhkbCharacter, bsraloader);
    hkbCharacterSetup *setup = arhkbCharacter.m_setup;
    if (setup && setup->m_data && setup->m_data->m_stringData &&
        LoadBehaviorHelper_BShkbUtils(apProjectPath,
                      setup->m_data->m_stringData->m_behaviorFilename.cString(),
                      bsraloader, arUniqueGraphA)) {
      BSStaticStringT<260> strprojectName, strprojectExtension;
      FilePathUtilities::SplitExt(apProjectFilename, strprojectName,
                                  strprojectExtension);
      BSFixedString name;
      BSFixedString_operator_assign_BSFixedString_2(&arProjectName,
                    static_cast<BSFixedString &&>(
                        *BSFixedString_ctor_char(&name, strprojectName.c_str())));
      BSFixedString_dtor(&name);
      if (LoadRig_char_hkbProjectData_hkbCharacter_hkbAssetLoader(apProjectPath, *project, arhkbCharacter, bsraloader))
        success = true;
    }
  }
  BSResourceAssetLoader_dtor(&bsraloader);
  return success;
}
} // namespace BShkbUtils
}   // namespace ns_BShkbUtils_LoadBehaviorProject

// @f4 0x1417040d0
namespace ns_BShkbUtils_SetResourceIDs {
template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T* val() const { return m_pntr; }

    T* m_pntr;
};

class hkStringPtr
{
public:
    const char* cString() const { return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~static_cast<uintptr_t>(1)); }

    const char* m_stringAndFlag;
};

template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int index) const { return m_data[index]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbAssetBundleStringData
{
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr> m_assetNames;
};

class hkbCharacterStringData
{
public:
    uint8_t pad00[0x30];
    hkArray<hkbAssetBundleStringData> m_animationNames;
    hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
};

class hkbCharacterData
{
public:
    uint8_t pad00[0xB0];
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

class hkbCharacterSetup
{
public:
    uint8_t pad00[0x40];
    hkRefPtr<const hkbCharacterData> m_data;
};

class hkbProjectStringData
{
public:
    uint8_t pad00[0x50];
    hkStringPtr m_animationPath;
};

class hkbProjectData
{
public:
    uint8_t pad00[0x20];
    hkRefPtr<hkbProjectStringData> m_stringData;
};

class hkbCharacter
{
public:
    uint8_t pad00[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;
    uint8_t pad80[0x8];
    hkRefPtr<hkbProjectData> m_projectData;
};

template <uint32_t N>
class BSStaticStringT
{
public:
    BSStaticStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const { return (usLength == 0xFFFF) ? static_cast<uint32_t>(strlen(pString)) : usLength; }
    void SetAt(size_t index, char character)
    {
        if (pString && index < GetLength())
        {
            pString[index] = character;
        }
    }

    char cBuffer[N];
    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

namespace FilePathUtilities
{
bool Join(const char* apFirst, const char* apSecond, BSStaticStringT<260>& arResult);
bool NormPath(const char* apPath, BSStaticStringT<260>& arResult, bool abLowerCase);
}

namespace BSResource
{
struct ID
{
    ID(const char* apName);
    ID& operator=(const ID& arID)
    {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

namespace BShkbHkxDB
{
struct NameContext
{
    NameContext(const char* apName);

    char cBuffer[0x108];
    const char* pName;
};

struct AnimFileInfo
{
    BSResource::ID id;
    uint8_t pad0C[0x14];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        T* items = static_cast<T*>(this->data);
        return items[index];
    }
};

namespace BShkbUtils
{
void SetResourceIDs(const char* apPath, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFiles);
}

// src: PC_PDB_2019 0x1417040d0
void BShkbUtils::SetResourceIDs(const char* apPath, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFiles)
{
    const hkbCharacterStringData* pStringData = (arCharacter.m_setup && arCharacter.m_setup->m_data) ? arCharacter.m_setup->m_data->m_stringData.val() : nullptr;
    const hkbProjectStringData* pProjectData = arCharacter.m_projectData ? arCharacter.m_projectData->m_stringData.val() : nullptr;
    if (pStringData && pProjectData)
    {
        BSStaticStringT<260> basePath;
        FilePathUtilities::Join(apPath, pProjectData->m_animationPath.cString(), basePath);
        const int animationCount = pStringData->m_animationNames.getSize();
        if (animationCount >= 0 && (pStringData->m_animationBundleFilenameData.getSize() == 0 || arFiles.size == static_cast<uint32_t>(pStringData->m_animationBundleFilenameData.getSize())) && arFiles.size == static_cast<uint32_t>(animationCount))
        {
            for (uint32_t i = 0; i < arFiles.size; ++i)
            {
                for (int j = 0; j < pStringData->m_animationNames[i].m_assetNames.getSize(); ++j)
                {
                    BSStaticStringT<260> fileName;
                    if (pStringData->m_animationNames[i].m_assetNames[j].cString())
                    {
                        FilePathUtilities::Join(basePath.c_str(), pStringData->m_animationNames[i].m_assetNames[j].cString(), fileName);
                    }
                    else if (static_cast<int>(i) < pStringData->m_animationBundleFilenameData.getSize() && j < pStringData->m_animationBundleFilenameData[i].m_assetNames.getSize())
                    {
                        FilePathUtilities::Join(basePath.c_str(), pStringData->m_animationBundleFilenameData[i].m_assetNames[j].cString(), fileName);
                    }
                    FilePathUtilities::NormPath(fileName.c_str(), fileName, true);
                    if (fileName.GetLength() != 0)
                    {
                        fileName.SetAt(static_cast<size_t>(fileName.GetLength()) - 1, 'x');
                    }
                    BShkbHkxDB::NameContext context(fileName.c_str());
                    arFiles[i].id = BSResource::ID(context.pName);
                }
            }
        }
    }
}
}   // namespace ns_BShkbUtils_SetResourceIDs

// @f4 0x1417043a0
namespace ns_BShkbUtils_GetCurrentVariableSetFromGraph {
class hkbBehaviorGraphData;
class hkbGeneratorSyncInfo;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
class hkbVariableValueSet;
struct hkbNodeInfo;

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

// Member names and extents follow the executable's class reflection.
class hkbBehaviorGraph : public hkbGenerator
{
public:
    void initVariablesBeforeActivate();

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
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<int> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbBehaviorGraph) == 0x1b0, "Behavior graph size");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");
static_assert(offsetof(hkbBehaviorGraph, m_isActive) == 0x1aa, "Behavior graph active flag");

namespace BShkbUtils
{
// src: PC_PDB_2019 0x1417043a0
hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* graph)
{
    hkbVariableValueSet* values = graph ? graph->m_variableValueSet.val() : 0;
    if (!values && graph && !graph->m_isActive)
    {
        graph->initVariablesBeforeActivate();
        values = graph->m_variableValueSet.val();
    }
    return values;
}
}
}   // namespace ns_BShkbUtils_GetCurrentVariableSetFromGraph

// @f4 0x141704c20
namespace ns_BShkbUtils_GetActiveClips {
struct Object
{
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
    void* unk80;
};

struct ClipAddingFunctor
{
    void* vftable;
    void* data;
};

struct ClipParams
{
    float value;
    int first;
    int second;
    bool flag;
};

extern void* ClipAddingFunctor_vftable[];
extern bool BShkbUtils_GraphInspection(ClipParams* params, Object* object, ClipAddingFunctor* functor);

bool BShkbUtils_GetActiveClips(Object* object, float value, void* data)
{
    if (object->unk80)
    {
        ClipAddingFunctor functor = { ClipAddingFunctor_vftable, data };
        ClipParams params;
        params.value = value;
        *reinterpret_cast<uint64_t*>(&params.first) = 0x10001;
        params.flag = false;
        return BShkbUtils_GraphInspection(&params, object, &functor);
    }
    return false;
}
}   // namespace ns_BShkbUtils_GetActiveClips

// @f4 0x14170a090
namespace ns_LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8 {
// src: PC_PDB_2019 0x14170a090 (graph layout and parameter types)
class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: RTTI and the node type checks
class hkbNode : public hkbBindable
{
public:
    enum NodeType
    {
        NODE_TYPE_BEHAVIOR_REFERENCE = 2,
        NODE_TYPE_CLIP = 4,
        NODE_TYPE_STATE_MACHINE = 8
    };

    uint64_t m_userData;
    hkStringPtr m_name;
    uint16_t m_id;
    uint8_t m_cloneState;
    uint8_t m_type;
    uint32_t unknown44;
};

class hkbGenerator : public hkbNode
{
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
};

class hkbBehaviorGraph : public hkbGenerator
{
};

// src: RTTI and PC_PDB_2019 0x1418a9dc0
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    hkStringPtr m_behaviorName;
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

// src: PC_PDB_2019 0x14170a090 (loaded behavior array element)
struct LoadedBehavior
{
    hkRefPtr<hkbBehaviorGraph> behavior;
};

// src: PC_PDB_2019 0x14170a090 (small array specialization)
template <unsigned int Size>
class BSTSmallArrayHeapAllocator
{
protected:
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        unsigned char inlineData[Size];
    };

    const void* GetData() const
    {
        return capacityAndFlags >> 31 ? inlineData : heapData;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U value);

    template <class U>
    uint32_t Find(const U& value) const
    {
        uint32_t result = UINT32_MAX;
        for (uint32_t index = 0; index < size && result == UINT32_MAX; ++index)
        {
            if (value == static_cast<const T*>(data)[index])
                result = index;
        }
        return result;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 0x141635740 and 0x1416351a0 (traverser member types)
struct BSTObjectArenaScrapAlloc;

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    void* freeList;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy
{
    void* root;
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    uint64_t unknown20;
    uint64_t unknown28;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141705c30
class GraphTraverser
{
public:
    GraphTraverser(int flags, hkbNode* root);
    hkbNode* Next();

    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> pendingNodes;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visitedNodes;
};
}

// src: PC_PDB_2019 0x141b457e0 (static path string) and the length and character accesses
template <unsigned int Size>
class BSStaticStringT
{
public:
    BSStaticStringT() : text(nullptr), length(0), capacity(0) {}

    unsigned int GetLength() const
    {
        return length == UINT16_MAX ? static_cast<unsigned int>(strlen(text)) : length;
    }

    void SetAt(size_t index, char value)
    {
        if (text && index < GetLength())
            text[index] = value;
    }

    const char* GetCString() const { return text ? text : ""; }

private:
    char buffer[Size];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStaticStringT<260> StaticPath;
void BSTBTreePolicy_dtor_BShkbAnimationGraph(void* policy);
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
namespace FilePathUtilities
{
bool SplitPath(const char* input, StaticPath& path, StaticPath& filename);
}

// src: reasoned name for the length covering both names
static inline int MaxNameLength(int left, int right)
{
    return left > right ? left : right;
}

// src: PC_PDB_2019 0x14170a090
void LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(
    hkbBehaviorGraph& arRoot, const BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>& arLoadedSubBehaviorA, bool abSetIDs,
    unsigned char ucNodeIDPrefix, BSScrapArray<hkRefPtr<hkbBehaviorGraph>>& arLinkedBehaviorA, unsigned short& usrCount,
    bool abAssignClipGeneratorsAsQuerySingletonC)
{
    BShkbUtils::GraphTraverser traverser(0xc, &arRoot);

    hkbNode* node;
    while ((node = traverser.Next()) != nullptr)
    {
        if (abSetIDs && node->m_type == hkbNode::NODE_TYPE_STATE_MACHINE)
        {
            node->m_id = static_cast<unsigned short>(ucNodeIDPrefix * 0x200 + usrCount);
            ++usrCount;
        }

        if (abAssignClipGeneratorsAsQuerySingletonC && node->m_type == hkbNode::NODE_TYPE_CLIP)
            node->m_userData = 4;

        if (node->m_type == hkbNode::NODE_TYPE_BEHAVIOR_REFERENCE)
        {
            hkbBehaviorReferenceGenerator& reference = static_cast<hkbBehaviorReferenceGenerator&>(*node);
            for (uint32_t index = 0; index < arLoadedSubBehaviorA.GetSize(); ++index)
            {
                if (reference.m_behavior)
                    break;

                StaticPath path;
                StaticPath filename;
                if (FilePathUtilities::SplitPath(reference.m_behaviorName, path, filename) && filename.GetLength())
                {
                    filename.SetAt(static_cast<size_t>(filename.GetLength()) - 1, 'b');
                    if (!arLoadedSubBehaviorA[index].behavior)
                        continue;

                    if (_strnicmp(filename.GetCString(), arLoadedSubBehaviorA[index].behavior->m_name,
                                  MaxNameLength(static_cast<int>(filename.GetLength()),
                                                arLoadedSubBehaviorA[index].behavior->m_name.getLength())) == 0)
                    {
                        reference.m_userData = 1;
                        reference.setBehavior(arLoadedSubBehaviorA[index].behavior);
                        if (arLinkedBehaviorA.Find(arLoadedSubBehaviorA[index].behavior) == UINT32_MAX)
                        {
                            arLinkedBehaviorA.Add(arLoadedSubBehaviorA[index].behavior.val());
                            LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(*arLoadedSubBehaviorA[index].behavior.val(), arLoadedSubBehaviorA, abSetIDs,
                                          ucNodeIDPrefix, arLinkedBehaviorA, usrCount,
                                          abAssignClipGeneratorsAsQuerySingletonC);
                        }
                    }
                }
            }
        }
    }
    BSTBTreePolicy_dtor_BShkbAnimationGraph(&traverser.visitedNodes);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&traverser.pendingNodes);
}
}   // namespace ns_LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8

// @f4 0x14170a450
namespace ns_QuickSort_BShkbUtils {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BShkbUtils(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BShkbUtils(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BShkbUtils(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BShkbUtils(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BShkbUtils(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BShkbUtils(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BShkbUtils

// @f4 0x14170a4d0
namespace ns_QuickSort_BSBoneLODSetting_BSTArrayHeapAllocator {
struct BSBoneLODSetting;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& lhs, const T& rhs) const;
};

template <class T, class Functor, class Allocator>
uint32_t ArrayPartitionRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Allocator>
void QuickSort(BSTArray<T, Allocator>& arArray);

// src: PC_PDB_2019 0x14170a4d0
template <>
void QuickSort<BSBoneLODSetting, BSTArrayHeapAllocator>(
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>& arArray) {
    const ArrayQuickSortFunctor<BSBoneLODSetting> compare = {};
    const uint32_t count = arArray.size;
    if (count > 1) {
        const uint32_t hi = count - 1;
        if (0 < hi) {
            const uint32_t pivot = ArrayPartitionRecursive(arArray, compare, 0, hi);
            if (pivot > 0) {
                ArrayQuickSortRecursive(arArray, compare, 0, pivot - 1);
            }
            if (pivot < arArray.size - 1) {
                ArrayQuickSortRecursive(arArray, compare, pivot + 1, hi);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSBoneLODSetting_BSTArrayHeapAllocator

// @f4 0x14170a640
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils {
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbUtils(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint16_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbUtils(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils

// @f4 0x14170a7b0
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_2 {
struct FixedStr {
    void* pData;
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbUtils(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbUtils_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14170a7b0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbUtils_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BShkbUtils(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BShkbUtils(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_2

// @f4 0x14170a920
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_3 {
struct FixedStr { void* pData; };

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BSFixedString_operator_assign_BSFixedString(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbUtils_2(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const FixedStr* value);

struct ScatterEntry {
    FixedStr key;
    FixedStr value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const FixedStr& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        BSFixedString_ctor_BSFixedString(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbUtils_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x14170a920
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const FixedStr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSFixedString_operator_assign_BSFixedString(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbUtils_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BShkbUtils_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BShkbUtils_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_3

// @f4 0x14170aa90
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BShkbUtils {
void BSTBTreePolicy_InsertEntryAtRoot_BShkbUtils(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BShkbUtils(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_BShkbUtils(first, second, third, fourth, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BShkbUtils

// @f4 0x14170aab0
namespace ns_BSTBTreePolicy_SetAtImpl_BShkbUtils {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BShkbUtils(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BShkbUtils(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BShkbUtils(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BShkbUtils

// @f4 0x14170aad0
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbUtils {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_BShkbUtils(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_BShkbUtils(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl_BShkbUtils(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        BSTScatterTableBase_Rehash_BShkbUtils(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbUtils

// @f4 0x14170ab60
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbUtils_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbUtils_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbUtils_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbUtils_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbUtils_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbUtils_2

// @f4 0x14170abf0
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbUtils_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbUtils_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbUtils_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbUtils_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbUtils_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbUtils_3

// @f4 0x14170acb0
namespace ns_hkArrayUtil_constructWithCopy_hkbAnimationBindingWithTriggers_Trigger {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
};
struct hkbAnimationBindingWithTriggers {
  struct Trigger {
    float m_localTime;
    hkbEventProperty m_event;
    __forceinline Trigger(const Trigger &o) throw() : m_localTime(o.m_localTime), m_event(o.m_event) {}
  };
};

// src: PC_PDB_2019 0x14170acb0
void hkArrayUtil_constructWithCopy_hkbAnimationBindingWithTriggers_Trigger(hkbAnimationBindingWithTriggers::Trigger *t, int n, const hkbAnimationBindingWithTriggers::Trigger &tcopy) {
  hkArrayUtil::constructWithCopy(t, n, tcopy, hkTrait::TypeIsClass());
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkbAnimationBindingWithTriggers_Trigger

// @f4 0x14170add0
namespace ns_hkAllocateStack_hkbStateMachine_ProspectiveTransitionInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_hkbStateMachine_ProspectiveTransitionInfo(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbStateMachine_ProspectiveTransitionInfo

// @f4 0x14170ae20
namespace ns_hkDeallocateStack_hkbStateMachine_ProspectiveTransitionInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x10 bytes.  src: reasoned name
struct Entry10 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hkbStateMachine_ProspectiveTransitionInfo(Entry10* block, int count)
{
    int size = (count * (int)sizeof(Entry10) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbStateMachine_ProspectiveTransitionInfo

// @f4 0x14170aeb0
namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hkRefPtr<hkbBehaviorGraph>>: a BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>.
class HkRefPtrHkbBehaviorGraphScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HkRefPtrHkbBehaviorGraphScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HkRefPtrHkbBehaviorGraphScrapArray* HkRefPtrHkbBehaviorGraphScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
    return this;
}
}   // namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_ctor

// @f4 0x14170af20
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>
class HkRefPtrHkbBehaviorGraphScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HkRefPtrHkbBehaviorGraphScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HkRefPtrHkbBehaviorGraphScrapBSTArray* HkRefPtrHkbBehaviorGraphScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
    return this;
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_ctor

// @f4 0x14170afb0
namespace ns_BSTBTree_ctor_BShkbUtils {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BShkbUtils(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BShkbUtils
