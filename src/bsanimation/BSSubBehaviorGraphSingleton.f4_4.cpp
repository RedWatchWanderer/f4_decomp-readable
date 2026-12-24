// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417141d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_LoadAppropriateDataFunctor_operator_call {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS

namespace BSContainer { enum ForEachResult : int { kStop, kContinue }; }
class hkRootLevelContainer;
class hkLoader : public hkReferencedObject {
    hkArray<class hkResource*> m_loadedData;
};
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
    virtual const BSFixedString& GetDataName() const = 0;
};
namespace BShkbHkxDB {
struct DBTraits;
class hkxDBData : public hkLoader, public BSAnimationDBData {
public:
    hkRootLevelContainer *pContainer;
};
class QueuedHandles {
public:
    bool AddhkxRequestExtensionFixed(const char *apFilename);
};
}
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
struct EntryBase {
    unsigned NameID[3];
    volatile unsigned Ctrl;
    void *pStream;
};
template<class T, class Args> class Entry : public EntryBase {
public:
    Entry *pNext;
    T Data;
    unsigned UserFlags;
};
template<class E, class DB> class RHandleType {
public:
    E *pEntry;
    bool IsLoaded() const {
        if (!pEntry)
            return false;
        const unsigned state = pEntry->Ctrl & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};
}
typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs> AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, AnimationDB> AnimationHandle;
namespace BShkbHkxDBUtils { const BSFixedString& QhkxDBDataName(); }

extern const char string_2[];
template<int N> class BSStaticStringT {
public:
    char buffer[N];
    char *pString;
    unsigned short sLen, sMaxLen;
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStaticStringT() { pString = 0; }
    const char *c_str() const { return pString ? pString : string_2; }
};
typedef BSStaticStringT<260> PathString;
namespace FilePathUtilities {
bool SplitPath(const char *, PathString&, PathString&);
bool SplitExt(const char *, PathString&, PathString&);
bool Join(const char *, const char *, PathString&);
}
// The string setter receives the base address of the fixed buffer.
extern bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void *self, const char *apString, unsigned __int64 auiMaxLen);
extern void GetAnimationFilenameFromPath_char_BSStaticStringT_260_BSFixedString(const char *apAnimationFilePath, PathString& arFilenameWithExtension,
                          BSFixedString& arFilenameSansExtension);

class hkaAnimationBinding : public hkReferencedObject {};
class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    struct Trigger;
    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger> m_triggers;
    hkStringPtr m_name;
    hkbAnimationBindingWithTriggers();
};
class hkbNode : public hkReferencedObject {
public:
    char bindableState[0x20];
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    void *m_nodeInfo;
};
class hkbBehaviorGraph : public hkbNode {};
class hkbGenerator : public hkbNode {
    char m_partitionInfo[40];
    void *m_syncInfo;
    int m_pad;
};
class hkbClipGenerator : public hkbGenerator {
public:
    hkStringPtr m_animationBundleName, m_animationName;
};
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
    hkStringPtr m_behaviorName;
};
enum hkbNodeType { HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR = 2, HKB_NODE_TYPE_CLIP_GENERATOR = 4 };

extern const hkClass hkbBehaviorGraphClass_2;
extern const char *hkClass_getName(const hkClass *self);
extern void *hkRootLevelContainer_findObjectByType(const hkRootLevelContainer *self, const char *typeName, const void *prevObject);
// Cleanup receives the addresses of the node set and arena subobjects.
extern void BSTBTreePolicy_dtor_BShkbAnimationGraph(void *seenNodes);
extern void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(void *visitQueue);
namespace BShkbUtils {
unsigned RetrieveBindingFromContainer(hkRootLevelContainer&, hkaAnimationBinding*&, const char *);
class GraphTraverser {
    struct NodeArena { void *storage[8]; } VisitQueue;
    struct NodeSet { void *storage[4]; } SeenNodes;
    int Flags;
public:
    GraphTraverser(int, hkbNode*);
    hkbNode *Next();
    ~GraphTraverser() {
        BSTBTreePolicy_dtor_BShkbAnimationGraph(&SeenNodes);
        BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&VisitQueue);
    }
};
}

struct LoadedBehavior;
// Construction passes the address of the destination followed by the referenced graph.
extern void LoadedBehavior_ctor_hkbBehaviorGraph(LoadedBehavior*, hkReferencedObject*);
struct LoadedBehavior {
    hkbBehaviorGraph *spLoadedBehavior;
    explicit LoadedBehavior(hkbBehaviorGraph *graph) { LoadedBehavior_ctor_hkbBehaviorGraph(this, graph); }
    ~LoadedBehavior() {
        if (spLoadedBehavior)
            spLoadedBehavior->removeReference();
    }
};

typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> StringArray;

static __forceinline const BSFixedString& GetPath(const StringArray& array, unsigned index) {
    const BSFixedString *paths = static_cast<const BSFixedString*>(array.data);
    return paths[index];
}

typedef BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> > BehaviorArray;
extern unsigned BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add(BehaviorArray *self, const LoadedBehavior& aValue);
extern bool IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr(const StringArray& arArray, const hkStringPtr& arValue);
extern unsigned BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_hkStringPtr(StringArray *self, hkStringPtr name);
namespace BSCRC32 { void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue); }

struct BehaviorRef {
    hkbBehaviorGraph *pPtr;
    BehaviorRef() : pPtr(0) {}
    ~BehaviorRef() {
        if (pPtr)
            pPtr->removeReference();
    }
    __forceinline hkbBehaviorGraph *operator=(hkbBehaviorGraph *rhs) {
        hkbBehaviorGraph *old = pPtr;
        pPtr = rhs;  // Q14: store before addReference keeps r15 and dead old-ref alignment pad
        if (rhs)
            rhs->addReference();
        if (old)
            old->removeReference();
        return pPtr;
    }
    operator hkbBehaviorGraph*() const { return pPtr; }
};

struct BindingPtr {
    hkbAnimationBindingWithTriggers *ptr;
    BindingPtr() : ptr(0) {}
    void release() {
        if (ptr)
            ptr->removeReference();
    }
    void acquire(hkbAnimationBindingWithTriggers *binding) {
        if (binding) {
            binding->addReference();
            ptr = binding;
        }
    }
};
struct ScopedBindingPtr : BindingPtr {
    ~ScopedBindingPtr() { release(); }
};
struct BindingEntry {
    BSFixedString key;
    BindingPtr value;
    BindingEntry *next;
};
struct BindingKernel;
struct NoOpPreviousValueFunctor {};
// The insert takes the kernel and table separately and reads a single binding pointer by reference.
extern bool BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2(BindingKernel *self, BindingEntry *apTable, unsigned auiHashValue,
                          const BSFixedString& aKey, const BindingPtr& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
// Rehash receives the same kernel as the insert.
extern void BSTScatterTableBase_Rehash_BSSubBehaviorGraphSingleton_2(BindingKernel *self);
struct BindingKernel {
    unsigned uiOffset, uiSize, uiFree, uiLastFree;
    BindingEntry *pSentinel;
    void *pAllocator;
    BindingEntry *pTable;

    __forceinline bool GetAt(const BSFixedString& key, BindingPtr& value, bool requireBinding = false) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        BindingEntry *found = 0;
        if (pTable) {
            BindingEntry *slot = &pTable[hash & (uiSize - 1)];
            if (slot && slot->next) {
                do {
                    if (slot->key.pData == key.pData) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != pSentinel);
            }
        }
        BindingEntry *entry = found;
        bool ok = entry != 0;
        if (ok) {
            hkbAnimationBindingWithTriggers* binding = entry->value.ptr;
            if (!binding)
                return !requireBinding;
            value.acquire(binding);
        }
        return ok;
    }
    __forceinline void SetAt(const BSFixedString& key, const BindingPtr& value) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        const unsigned savedHash = hash;
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2(this, pTable, savedHash, key, value, previous))
            BSTScatterTableBase_Rehash_BSSubBehaviorGraphSingleton_2(this);
    }
};
extern BindingEntry *BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton_2(BindingKernel *self, BindingEntry *apTable);
extern BSFixedString *BSFixedString_ctor_BSFixedString(BSFixedString *self, const BSFixedString& aRhs);

// @f4-second-body 0x141712c50
BindingEntry *BSTScatterTableEntry_ctor_BSSubBehaviorGraphSingleton(BindingEntry *self, BindingEntry *apNext, const BSFixedString& aKey, const BindingPtr& aValue) {
    BSFixedString_ctor_BSFixedString(&self->key, aKey);  // Q14: direct copy-ctor call avoids placement-new null test
    self->value.ptr = aValue.ptr;
    if (aValue.ptr)
        aValue.ptr->addReference();
    self->next = apNext;
    return self;
}

// @f4-second-body 0x1416f9220
const BindingPtr& BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(BindingPtr *self, const BindingPtr& aRhs) {
    hkbAnimationBindingWithTriggers *rhs = aRhs.ptr;
    hkbAnimationBindingWithTriggers *old = self->ptr;
    if (rhs != old) {
        if (rhs)
            rhs->addReference();
        self->ptr = rhs;
        if (old)
            old->removeReference();
    }
    return *self;
}

// @f4-second-body 0x141712710
bool BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2(BindingKernel *self, BindingEntry *apTable, unsigned auiHashValue,
                   const BSFixedString& aKey, const BindingPtr& aValue,
                   NoOpPreviousValueFunctor& arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool result = false;
    if (apTable) {
        BindingEntry *slot = &apTable[(self->uiSize - 1) & size_t(auiHashValue)];
        if (!slot->next) {
            BSTScatterTableEntry_ctor_BSSubBehaviorGraphSingleton(slot, self->pSentinel, aKey, aValue);
            --self->uiFree;
            result = true;
        } else {
            BindingEntry *current = slot;
            do {
                if (current->key.pData == aKey.pData) {
                    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(&current->value, aValue);
                    result = true;
                    break;
                }
                current = current->next;
            } while (current != self->pSentinel);
            if (!result) {
                BindingEntry *available = BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton_2(self, apTable);
                if (available) {
                    unsigned hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key.pData), 0);
                    BindingEntry *head = &apTable[(self->uiSize - 1) & size_t(hash)];
                    if (slot == head) {
                        BSTScatterTableEntry_ctor_BSSubBehaviorGraphSingleton(available, slot->next, aKey, aValue);
                        slot->next = available;
                    } else {
                        while (head->next != slot)
                            head = head->next;
                        memcpy_s(available, sizeof(BindingEntry), slot, sizeof(BindingEntry));
                        head->next = available;
                        BSTScatterTableEntry_ctor_BSSubBehaviorGraphSingleton(slot, self->pSentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}

struct BindingMap {
    void *policy;
    BindingKernel kernel;
};
struct SharedBehaviorGraphData {
    BindingMap AnimationBindingMap;
    char mNameToEventID[48], mNameToVariableID[48], mNameToCharacterPropertyID[48];
    hkbBehaviorGraph *pRootSubGraph;
    BehaviorArray LoadedSubBehaviorA;
    char StateMachineTemplateMap[48];
    hkReferencedObject *spGlobalTransitionData;
};
class BSSubBehaviorGraphSingletonData {
public:
    char taskState[64];
    SharedBehaviorGraphData SharedData;
    void *spSubBehaviorHandles;
    StringArray LoadedBehaviorFileA, AnimationPathA;
    const BSFixedString GraphNameC;
    unsigned __int64 IdentifierC;
    unsigned short usUseCount;
    unsigned char ucID;
    bool bFinishedLoading, bFoundSubgraphFilenames;
};
class QueuedSubBehaviorHandles : public BShkbHkxDB::QueuedHandles {};
class SubBehaviorCollection;
// Both callers dereference the returned smart pointer once to reach the queue.
extern QueuedSubBehaviorHandles *const &BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow(SubBehaviorCollection *self);

namespace {
// The call operator reads the data and queue pointers before updating the queued flag.
struct LoadAppropriateDataFunctor {
    BSSubBehaviorGraphSingletonData *pData;
    SubBehaviorCollection *pQueue;
    bool bQueued;
    BSContainer::ForEachResult operator()(const BSFixedString& arName, const AnimationHandle& arHandle);
};

// src: PC_PDB_2019 0x1417141d0
BSContainer::ForEachResult LoadAppropriateDataFunctor::operator()(const BSFixedString& arName, const AnimationHandle& arHandle) {
    hkRootLevelContainer *container;
    if (arHandle.IsLoaded() && arHandle.pEntry->Data &&
        arHandle.pEntry->Data->GetDataName().pData == BShkbHkxDBUtils::QhkxDBDataName().pData) {
        BShkbHkxDB::hkxDBData *data = static_cast<BShkbHkxDB::hkxDBData*>(arHandle.pEntry->Data);
        container = data ? data->pContainer : 0;
    } else {
        container = 0;
    }
    BehaviorRef behavior;
    if (!container)
        return BSContainer::kContinue;
    hkaAnimationBinding *pbinding = 0;
    BShkbUtils::RetrieveBindingFromContainer(*container, pbinding, arName.QString());
    if (pbinding) {
        PathString tempString;
        BSFixedString animationNameMapLookup;
        {
            const char *file = arName.QString();
            PathString root, path;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&tempString, file, 0);
            FilePathUtilities::SplitPath(tempString.c_str(), path, tempString);
            FilePathUtilities::SplitExt(tempString.c_str(), root, path);
            animationNameMapLookup = BSFixedString(root.c_str());
        }
        ScopedBindingPtr spbwt;
        if (!pData->SharedData.AnimationBindingMap.kernel.GetAt(animationNameMapLookup, spbwt, true)) {
            hkRefPtr<hkbAnimationBindingWithTriggers> binding;
            hkbAnimationBindingWithTriggers *raw = new hkbAnimationBindingWithTriggers;
            spbwt.acquire(raw);
            binding.setAndDontIncrementRefCount(raw);  // Q14: dead old-ref check after acquire aligns +0x0280
            spbwt.ptr->m_binding = pbinding;
            pData->SharedData.AnimationBindingMap.kernel.SetAt(animationNameMapLookup, spbwt);
        }
    } else {
        hkbBehaviorGraph *graph = static_cast<hkbBehaviorGraph*>(
            hkRootLevelContainer_findObjectByType(container, hkClass_getName(&hkbBehaviorGraphClass_2), 0));
        if (behavior = graph) {
            LoadedBehavior temp(behavior);
            BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add(&pData->SharedData.LoadedSubBehaviorA, temp);
        }
        if (!pData->bFoundSubgraphFilenames) {
            BShkbUtils::GraphTraverser traverser(12, behavior);
            PathString animationFileWithExtension, animationFullPath;
            BSFixedString mapNameLookup;
            while (hkbNode *node = traverser.Next()) {
                if (node->m_type == HKB_NODE_TYPE_CLIP_GENERATOR && pData->AnimationPathA.size) {
                    const char *animation = static_cast<hkbClipGenerator*>(node)->m_animationName.cString();
                    if (!animation)
                        continue;
                    GetAnimationFilenameFromPath_char_BSStaticStringT_260_BSFixedString(animation, animationFileWithExtension, mapNameLookup);
                    ScopedBindingPtr spbwt;
                    // A present key with a null value already has a pending request.
                    BindingPtr empty;
                    if (!pData->SharedData.AnimationBindingMap.kernel.GetAt(mapNameLookup, spbwt)) {
                        pData->SharedData.AnimationBindingMap.kernel.SetAt(mapNameLookup, empty);
                        bool queued = false;
                        for (unsigned i = 0; i < pData->AnimationPathA.size && !queued; ++i) {
                            FilePathUtilities::Join(GetPath(pData->AnimationPathA, i).QString(),
                                                    animationFileWithExtension.c_str(), animationFullPath);
                            queued = BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow(pQueue)->AddhkxRequestExtensionFixed(animationFullPath.c_str());
                        }
                        bQueued = bQueued || queued;
                    }
                } else if (node->m_type == HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR) {
                    const hkStringPtr& name = static_cast<hkbBehaviorReferenceGenerator*>(node)->m_behaviorName;
                    if (!IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr(pData->LoadedBehaviorFileA, name)) {
                        BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_hkStringPtr(&pData->LoadedBehaviorFileA, name);
                        PathString path, behaviorFile, temp;
                        FilePathUtilities::SplitPath(arName.QString(), path, temp);
                        FilePathUtilities::SplitPath(name.cString(), temp, behaviorFile);
                        FilePathUtilities::Join(path.c_str(), behaviorFile.c_str(), behaviorFile);
                        bQueued = BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow(pQueue)->AddhkxRequestExtensionFixed(behaviorFile.c_str()) || bQueued;
                    }
                }
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_LoadAppropriateDataFunctor_operator_call
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
