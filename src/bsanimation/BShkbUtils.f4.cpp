// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "Setting.h"

// @f4 0x141704610
namespace ns_BShkbUtils_CreateBoneMapping {
struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (!count)
            DeleteThis();
        return count;
    }
    long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        T* incoming = other.m_pObject;
        if (previous != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSFlattenedBoneRef;

// An NiNode in the game; only what this function needs.
class BSFlattenedBoneTree : public NiAVObject
{
public:
    static bool GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&);
};

// Field names inferred: the getters read the tree at +00 and use a negative index for the tree itself.
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : iBoneIndex(-1) {}
    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int count);
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141704610
void CreateBoneMapping(const BSFixedString& arProjectName, const hkaSkeleton& arHavokSkeleton,
    NiAVObject& arGamebryoSkeleton, BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>& arBoneMappingA)
{
    unsigned int count = arHavokSkeleton.m_bones.getSize();
    arBoneMappingA.SetSize(count);
    for (unsigned int i = 0; i < count; ++i)
    {
        BSFlattenedBoneRef boneRef;
        BSFlattenedBoneTree::GetBoneByName(&arGamebryoSkeleton, BSFixedString(arHavokSkeleton.m_bones[i].m_name.cString()), boneRef);
        arBoneMappingA[i] = boneRef;
    }
}
}
}   // namespace ns_BShkbUtils_CreateBoneMapping

// @f4 0x1417060b0
namespace ns_BShkbUtils_SetupStateMachineTemplateMap {
// BShkbUtils::SetupStateMachineTemplateMap
// src: PC_PDB_2019 0x1417060b0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class hkbNode
{
public:
	char pad00[0x40];
	unsigned short m_id;
	signed char m_cloneState;
	unsigned char m_type;
	void* m_nodeInfo;
};

class hkbStateMachine : public hkbNode
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class PreviousValueFunctor>
	bool SetAt(Entry* apTable, unsigned int auiHash, const Key& aKey, const Value& aValue, PreviousValueFunctor& aPreviousValueFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	bool Insert(const Key& aKey, const Value& aValue)
	{
		unsigned int uiHash = this->GetHash(aKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!this->SetAt(this->kAllocator.pEntries, uiHash, aKey, aValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

typedef BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> SMEntry;
typedef BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<SMEntry>, 8> SMTraits;

struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
class BSTHashMap
{
public:
	unsigned __int64 uiPad00;
	BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
		BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > kTable;

	bool Insert(const Key& aKey, const Value& aValue) { return kTable.Insert(aKey, aValue); }
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
public:
	~BSTObjectArena();
	char pad00[0x40];
};

template <class T>
struct BSTScrapSetEntry
{
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
	~BSTBTreePolicy();
	char pad00[0x30];
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
	};
	BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

namespace BShkbUtils
{
	class GraphTraverser
	{
	public:
		GraphTraverser(int aiNodeTypes, hkbNode* apRoot);
		hkbNode* Next();

		BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> VisitQueue;
		BSTScrapSet<hkbNode*> SeenNodes;
	};

	void SetupStateMachineTemplateMap(hkbNode& arRootToTraverse, BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& arIdToStateMachineTemplateMap)
	{
		GraphTraverser traverser(4, &arRootToTraverse);
		for (hkbNode* pNode = traverser.Next(); pNode; pNode = traverser.Next())
		{
			if (pNode->m_type == 8)
			{
				hkbStateMachine& rstateMachine = static_cast<hkbStateMachine&>(*pNode);
				arIdToStateMachineTemplateMap.Insert(pNode->m_id, &rstateMachine);
			}
		}
	}
}
}   // namespace ns_BShkbUtils_SetupStateMachineTemplateMap

// @f4 0x1417069f0
namespace ns_LoadBehaviorHelper {
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

private:
  void *Reserve() throw();

public:
  void push(const T &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pPos) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};

class hkbNode : public hkReferencedObject {
public:
  char nodeData[0x43 - sizeof(hkReferencedObject)];
  unsigned char m_type;
};
class hkbBehaviorGraph : public hkbNode {
public:
  char graphData[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
};
class hkbBehaviorReferenceGenerator : public hkbNode {
public:
  char generatorData[0x88 - sizeof(hkbNode)];
  hkStringPtr m_behaviorName;
};
struct LoadedBehavior {
  hkbBehaviorGraph *graph;
  explicit LoadedBehavior(hkReferencedObject *value) throw();
  LoadedBehavior(const LoadedBehavior &other) throw();
  ~LoadedBehavior() throw() {
    if (graph)
      graph->removeReference();
  }
};
extern void LoadedBehavior_ctor_hkbBehaviorGraph(LoadedBehavior *, hkReferencedObject *) throw();
extern void LoadedBehavior_ctor_LoadedBehavior(LoadedBehavior *, const LoadedBehavior &) throw();
inline LoadedBehavior::LoadedBehavior(hkReferencedObject *value) throw() {
  LoadedBehavior_ctor_hkbBehaviorGraph(this, value);
}
inline LoadedBehavior::LoadedBehavior(const LoadedBehavior &other) throw() {
  LoadedBehavior_ctor_LoadedBehavior(this, other);
}

class BSResourceAssetLoader {
public:
  struct Methods {
    void *preceding[4];
    hkbBehaviorGraph *(*load)(BSResourceAssetLoader *, const char *,
                              const char *, const hkClass &);
  } *methods;
};
extern hkClass hkbBehaviorGraphClass_2;
struct SeenNodeSet {
  char treeState[32];
  ~SeenNodeSet() throw();
};
extern void BSTBTreePolicy_dtor_BShkbAnimationGraph(SeenNodeSet *) throw();
inline SeenNodeSet::~SeenNodeSet() throw() { BSTBTreePolicy_dtor_BShkbAnimationGraph(this); }
namespace BShkbUtils {
class GraphTraverser {
  BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32> VisitQueue;
  SeenNodeSet SeenNodes;
  int Flags;

public:
  GraphTraverser(int, hkbNode *) throw();
  hkbNode *Next() throw();
};
} // namespace BShkbUtils
typedef BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>
    BehaviorArena;
// src: PC_PDB_2019 0x1417069f0
hkbBehaviorGraph *
LoadBehaviorHelper(const char *apRootDir, const char *apFilename,
                   BSResourceAssetLoader &arResourceAssetLoader,
                   BehaviorArena &arUniqueGraphA) {
  hkRefPtr<hkbBehaviorGraph> graph;
  graph.setAndDontIncrementRefCount(arResourceAssetLoader.methods->load(
      &arResourceAssetLoader, apRootDir, apFilename, hkbBehaviorGraphClass_2));
  if (graph) {
    LoadedBehavior temp(graph);
    int found = -1, index = 0;
    for (BehaviorArena::const_iterator it = arUniqueGraphA.begin(),
                                       end = arUniqueGraphA.end();
         it != end; ++index, ++it) {
      if ((*it).graph == temp.graph) {
        found = index;
        break;
      }
    }
    if (found == -1)
      arUniqueGraphA.push(temp);
    BShkbUtils::GraphTraverser traverser(12, graph->m_rootGenerator);
    while (graph) {
      hkbNode *node = traverser.Next();
      if (!node)
        break;
      if (node->m_type != 2)
        continue;
      const char *filename = static_cast<hkbBehaviorReferenceGenerator *>(node)
                                 ->m_behaviorName.cString();
      if (filename &&
          !LoadBehaviorHelper(apRootDir, filename, arResourceAssetLoader,
                              arUniqueGraphA)) {
        graph = static_cast<hkbBehaviorGraph *>(0);
        break;
      }
    }
  }
  return graph;
}
}   // namespace ns_LoadBehaviorHelper

// @f4 0x141707140
namespace ns_LoadCharacterData {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS_2) { etMemContextS_2 = c; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

template <uint32_t SIZE>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace FilePathUtilities {
    bool Join(const char* apPath, const char* apFile, BSStaticStringT<260>& arResult);
}


class hkbProjectStringData : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_animationFilenames;
    hkArray<hkStringPtr> m_behaviorFilenames;
    hkArray<hkStringPtr> m_characterFilenames;
    hkArray<hkStringPtr> m_eventNames;
    hkStringPtr m_animationPath;
    hkStringPtr m_behaviorPath;
    hkStringPtr m_characterPath;
};

class hkbProjectData : public hkReferencedObject {
public:
    hkVector4f m_worldUpWS;
    hkRefPtr<hkbProjectStringData> m_stringData;
};

class hkbCharacterData;
extern const hkClass hkbCharacterDataClass;

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkbCharacterSetup();
    void setData(hkbCharacterData* apData);
    char cPad[0x68 - 0x10];
};

class hkbAssetLoader : public hkReferencedObject {
public:
    virtual void* loadAsset(const char* apRootPath, const char* apFilename, const hkClass& arClass) = 0;
};

class BSResourceAssetLoader : public hkbAssetLoader {
};

struct hkbBehaviorLoadingUtils {
    static void loadRetargetingSkeletonMappers(hkbCharacterSetup* apSetup, hkbAssetLoader& arLoader, const char* apPath, hkArray<hkStringPtr>& arLoadedFiles);
};

void LoadCharacterData_char_hkbProjectData_hkbCharacter_BSResourceAssetLoader(const char* apRootPath, hkbProjectData& arhkbProjectData, class hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader);

class hkbCharacter : public hkReferencedObject {
    friend void LoadCharacterData_char_hkbProjectData_hkbCharacter_BSResourceAssetLoader(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader);
public:
    char cPad[0x78 - 0x10];
    hkRefPtr<hkbCharacterSetup> m_setup;
private:
    void refreshOutput();
};

// src: PC_PDB_2019 0x141707140 (`anonymous namespace'::LoadCharacterData)
void LoadCharacterData_char_hkbProjectData_hkbCharacter_BSResourceAssetLoader(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader)
{
    MemoryContextScope kScope(0x73);
    BSStaticStringT<260> scharacterPath;
    hkbProjectStringData* pStringData = arhkbProjectData.m_stringData;
    FilePathUtilities::Join(apRootPath, pStringData->m_characterPath.cString(), scharacterPath);
    if (pStringData->m_characterFilenames.getSize() >= 1) {
        hkbCharacterData* pData = static_cast<hkbCharacterData*>(arResourceAssetLoader.loadAsset(scharacterPath.c_str(), pStringData->m_characterFilenames[0].cString(), hkbCharacterDataClass));
        if (pData) {
            hkbCharacterSetup* pSetup = new hkbCharacterSetup();
            pSetup->setData(pData);
            reinterpret_cast<hkReferencedObject*>(pData)->removeReference();
            arhkbCharacter.m_setup = pSetup;
            arhkbCharacter.refreshOutput();
            pSetup->removeReference();

            hkArray<hkStringPtr> loadedFilesA;
            hkbBehaviorLoadingUtils::loadRetargetingSkeletonMappers(arhkbCharacter.m_setup, arResourceAssetLoader, pStringData->m_animationPath.cString(), loadedFilesA);
        }
    }
}
}   // namespace ns_LoadCharacterData

// @f4 0x141707610
namespace ns_LoadRagdoll {
class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr m_name;
        hkStringPtr m_className;
        void* m_object;
    };

    void* findObjectByType(const char* typeName, const void* previousObject) const;

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants;
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaSkeletonMapperData
{
public:
    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;
};

class hknpRagdollData : public hkReferencedObject
{
public:
    unsigned char m_unknown010[0x68];
    hkRefPtr<const hkaSkeleton> m_skeleton;
};

class hkbRagdollInterface : public hkReferencedObject
{
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    float m_ragdollBlendOutTime;
    unsigned char m_worldFromModelModeData[8];
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    void* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkReferencedObject> m_characterControllerDriver;
    hkRefPtr<hkReferencedObject> m_footIkDriver;
    hkRefPtr<hkReferencedObject> m_handIkDriver;
    hkRefPtr<hkReferencedObject> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;

    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface
{
public:
    hkbnpSerializedRagdollInterface(hknpRagdollData* ragdollData);

    hknpRagdollData* m_ragdollData;
};

extern hkClass hknpRagdollDataClass_2;  // hknpRagdollDataClass
extern hkClass hkaSkeletonMapperClass_2;  // hkaSkeletonMapperClass

// src: PC_PDB_2019 0x141707610
namespace
{
bool LoadRagdoll(hkbCharacter& arhkbCharacter, hkRootLevelContainer const& arRootContainer)
{
    hknpRagdollData* ragdollData =
        static_cast<hknpRagdollData*>(arRootContainer.findObjectByType(hknpRagdollDataClass_2.getName(), nullptr));
    const hkaSkeleton* ragdollSkeleton = ragdollData ? ragdollData->m_skeleton : nullptr;
    bool loaded = false;
    bool result = ragdollSkeleton != nullptr;
    if (ragdollSkeleton)
    {
        hkbRagdollInterface* ragdollInterface = new hkbnpSerializedRagdollInterface(ragdollData);
        arhkbCharacter.setRagdollInterface(ragdollInterface);
        ragdollInterface->removeReference();

        for (hkaSkeletonMapper* mapper =
                 static_cast<hkaSkeletonMapper*>(arRootContainer.findObjectByType(hkaSkeletonMapperClass_2.getName(), nullptr));
             mapper != nullptr;
             mapper = static_cast<hkaSkeletonMapper*>(
                 arRootContainer.findObjectByType(hkaSkeletonMapperClass_2.getName(), mapper)))
        {
            if (mapper->m_mapping.m_skeletonA == ragdollSkeleton)
                arhkbCharacter.m_setup->m_ragdollToAnimationSkeletonMapper = mapper;
            if (mapper->m_mapping.m_skeletonB == ragdollSkeleton)
                arhkbCharacter.m_setup->m_animationToRagdollSkeletonMapper = mapper;
        }

        if (arhkbCharacter.m_ragdollDriver)
        {
            arhkbCharacter.m_ragdollDriver->m_useAsynchronousStepping = true;
            arhkbCharacter.m_ragdollDriver->m_autoAddRemoveRagdollToWorld = false;
        }
        loaded = true;
    }
    return loaded || result;
}
}  // namespace
}   // namespace ns_LoadRagdoll

// @f4 0x141708280
namespace ns_ConvertAnnotationsToTriggers {
struct hkaAnnotationTrack
{
    struct Annotation
    {
        float m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimatedReferenceFrame;

class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;                       // 0x10 (hkEnum<AnimationType,int>)
    float m_duration;                 // 0x14
    int m_numberOfTransformTracks;    // 0x18
    int m_numberOfFloatTracks;        // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;                        // 0x20
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;    // 0x28
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;    // 0x10
    hkRefPtr<hkaAnimation> m_animation;    // 0x18
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;                                                          // 0x10
    float m_weight;                                                             // 0x14
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights;   // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;       // 0x28
    hkRefPtr<hkaAnimationBinding> m_binding;                                    // 0x38
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

class hkbEventPayload;

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbClipTriggerArray;

// Stand-in: hkbGenerator's own and inherited (hkbNode, hkbBindable) members are not used here; the filler only
// places hkbClipGenerator's fields at their PC_PDB_2019 offsets (first one at 0x88).
class hkbGenerator : public hkReferencedObject
{
public:
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    void addTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation);

    hkStringPtr m_animationBundleName;              // 0x88
    hkStringPtr m_animationName;                    // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;       // 0x98
    unsigned int m_userPartitionMask;               // 0xa0
    float m_cropStartAmountLocalTime;               // 0xa4
    float m_cropEndAmountLocalTime;                 // 0xa8
    float m_startTime;                              // 0xac
    float m_playbackSpeed;                          // 0xb0
    float m_enforcedDuration;                       // 0xb4
    float m_userControlledTimeFraction;             // 0xb8
    short m_animationBindingIndex;                  // 0xbc
    signed char m_mode;                             // 0xbe (hkEnum<PlaybackMode,signed char>)
    char m_flags;                                   // 0xbf
    unsigned __int64 uiUnknownC0;                   // m_animDatas (hkArray), not used here
    unsigned __int64 uiUnknownC8;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;   // 0xd0
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    // reasoned names: the slot at 0x28 maps the table's event id before it reaches addTrigger
    virtual int getExternal(int internal) const;   // 20
    virtual int getInternal(int external) const;   // 28
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int auiSeed);
}


namespace BSStringPool {
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

struct BSTScatterTableEntry
{
    BSFixedString key;
    int value;
    BSTScatterTableEntry* pNext;
};

template<class K, class V, template<class, class> class Table>
class BSTHashMap;
template<class K, class V> class BSTDefaultScatterTable;

template<>
class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>
{
public:
    unsigned int size() const { return uiSize - uiFree; }

    BSTScatterTableEntry* GetAtImpl(BSTScatterTableEntry* apTable, unsigned int auiHash, const BSFixedString& akKey) const
    {
        BSTScatterTableEntry* pResult = 0;
        if (apTable) {
            BSTScatterTableEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key.pData == akKey.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEOL);
            }
        }
        return pResult;
    }

    bool GetAt(const BSFixedString& akKey, int& aValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        BSTScatterTableEntry* pEntry = GetAtImpl(pTable, uiHash, akKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    unsigned __int64 uiUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiSize;             // 0x0c
    unsigned int uiFree;             // 0x10
    unsigned int uiLastFree;         // 0x14
    BSTScatterTableEntry* pEOL;      // 0x18
    unsigned __int64 uiAllocator;    // 0x20
    BSTScatterTableEntry* pTable;    // 0x28
};


namespace {

// src: PC_PDB_2019 0x141708280
void ConvertAnnotationsToTriggers(hkbClipGenerator& arClipGenerator,
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arAnnotationToEventIdMap,
    const hkbSymbolIdMap* apEventIdMap)
{
    if (arAnnotationToEventIdMap.size() == 0)
        return;

    hkaAnimation* pAnimation = (arClipGenerator.m_animationControl && arClipGenerator.m_animationControl->m_binding)
        ? arClipGenerator.m_animationControl->m_binding->m_animation : hkRefPtr<hkaAnimation>();

    const int iNumTracks = pAnimation ? pAnimation->m_annotationTracks.getSize() : 0;
    for (int i = 0; i < iNumTracks; ++i) {
        const hkaAnnotationTrack& track = pAnimation->m_annotationTracks[i];
        const int iNumAnnotations = track.m_annotations.getSize();
        for (int j = 0; j < iNumAnnotations; ++j) {
            const hkaAnnotationTrack::Annotation& annotation = track.m_annotations[j];
            BSFixedString eventName(annotation.m_text.cString());
            int eventId = -1;
            arAnnotationToEventIdMap.GetAt(eventName, eventId);
            if (eventId != -1) {
                if (apEventIdMap)
                    eventId = apEventIdMap->getInternal(eventId);
                if (eventId != -1) {
                    hkbEventBase event = { eventId, 0 };
                    arClipGenerator.addTrigger(annotation.m_time, event, false, false, true);
                }
            }
        }
    }
}

}
}   // namespace ns_ConvertAnnotationsToTriggers

// @f4 0x141708a50
namespace ns_ClipAddingFunctor_operator_call {
class BSFixedString {
public:
	BSFixedString(const char* apString);
	BSFixedString(const BSFixedString& aRhs);
	~BSFixedString();
	void* pData;
};

template <unsigned int N>
class BSStaticStringT {
public:
	BSStaticStringT() : pString(0), uiLength(0) {}
	const char* c_str() const { return pString ? pString : ""; }

	char acBuffer[N];
	char* pString;
	unsigned int uiLength;
};

namespace FilePathUtilities {
bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}


struct hkaDefaultAnimationControl {
	char unk00[0x10];
	float fLocalTime;
};

class hkbClipGenerator {
public:
	char unk00[0x30];
	uint64_t uiType;
	hkStringPtr m_name;
	char unk40[0x48];
	hkStringPtr m_animationBundleName;
	hkStringPtr m_animationName;
	char unk98[0x18];
	float m_playbackSpeed;
	char unkB4[8];
	short m_animationBindingIndex;
	signed char m_mode;
	char m_flags;
	char unkC0[0x10];
	hkaDefaultAnimationControl* m_animationControl;
};

class hkbContext;

struct SubgraphIdentifier {
	uint64_t uiID;
};

void SubgraphIdentifier_ctor_void(SubgraphIdentifier* apID);

namespace BSBehaviorGraphSwapUtils {
bool GetIDForContext(const hkbContext& arContext, SubgraphIdentifier& arID);
}

namespace BShkbUtils {
struct RecursionParameters {
	float fBlendWeight;
	float fMotionWeight;
	unsigned short usUserData;
	unsigned char InactiveAndDepth;
	bool bUseNodeMap;
};
}

namespace AnimationGraphData {
struct WeightedClipData {
	WeightedClipData(uint64_t auiID, const char* apGraphName, const char* apClipName, float afSpeed, float afBlend, float afMotion, float afOffset, bool abA, short asIndex, bool abC)
		: uiID(auiID), GraphName(apGraphName), ClipName(apClipName), fSpeed(afSpeed), fBlend(afBlend), fMotion(afMotion), fOffset(afOffset), bA(abA), bB(asIndex == -1), bC(abC)
	{
	}

	uint64_t uiID;
	BSFixedString GraphName;
	BSFixedString ClipName;
	float fSpeed;
	float fBlend;
	float fMotion;
	float fOffset;
	bool bA;
	bool bB;
	bool bC;
};
}

class ClipArena {
public:
	void* BSTObjectArena_Reserve_BShkbUtils_5();
};

class ClipAddingFunctor {
public:
	virtual bool ClipAddingFunctor_operator_call(const hkbContext& arContext, float afTimeOffset, hkbClipGenerator& arClipGenerator, BShkbUtils::RecursionParameters& arRecursionParams);

	ClipArena* pArena;
};


// src: PC_PDB_2019 0x141708a50
bool ClipAddingFunctor::ClipAddingFunctor_operator_call(const hkbContext& arContext, float afTimeOffset, hkbClipGenerator& arClipGenerator, BShkbUtils::RecursionParameters& arRecursionParams)
{
	float fOffset = 0.0f;
	if (arClipGenerator.m_animationControl)
		fOffset = afTimeOffset + arClipGenerator.m_animationControl->fLocalTime;
	BSStaticStringT<260> animationName;
	BSStaticStringT<260> unused;
	FilePathUtilities::SplitExt(arClipGenerator.m_animationName.cString(), animationName, unused);
	SubgraphIdentifier identifier;
	SubgraphIdentifier_ctor_void(&identifier);
	BSBehaviorGraphSwapUtils::GetIDForContext(arContext, identifier);
	short sIndex = arClipGenerator.m_animationBindingIndex;
	AnimationGraphData::WeightedClipData kData(identifier.uiID, arClipGenerator.m_name.cString(), animationName.c_str(), arClipGenerator.m_playbackSpeed, arRecursionParams.fBlendWeight, arRecursionParams.fMotionWeight, fOffset, (arClipGenerator.m_flags & 4) > 0, sIndex, arClipGenerator.uiType == 8);
	void* pMem = pArena->BSTObjectArena_Reserve_BShkbUtils_5();
	if (pMem)
		new (pMem) AnimationGraphData::WeightedClipData(kData);
	return true;
}
}   // namespace ns_ClipAddingFunctor_operator_call
