// Functions of shared/animation/AnimationSystemFileLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/NiNode.h"

// @f4 0x1407fecd0  shared/animation/AnimationSystemFileLoadUtils.cpp:82
namespace ns_AnimationSystemUtils_QueueAnimationsForProject_AnimationSystemFileLoadUtils {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&&);
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};


template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    operator const T*() const { return pString ? pString : ""; }
    bool Set(const T*, size_t);

private:
    // Names inferred from the fixed-capacity path storage and its length fields.
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

namespace FilePathUtilities {
    bool SplitPath(const char*, BSStaticStringT<260>&, BSStaticStringT<260>&);
    bool SplitExt(const char*, BSStaticStringT<260>&, BSStaticStringT<260>&);
    bool Join(const char*, const char*, BSStaticStringT<260>&);
    bool NormPath(const char*, BSStaticStringT<260>&, bool);
}

namespace BShkbHkxDB {
    class QueuedHandles {
    public:
        bool AddRequest(const char*, bool, const BSFixedString&);
    };
}

namespace BShkbHkxDBUtils {
    const BSFixedString& QhkxDBDataName();
}
// BShkbHkxDBUtils::QProjecthkxDBDataName (not in the shared symbol map)
const BSFixedString& BShkbHkxDBUtils_QProjecthkxDBDataName();

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t i) const { return GetData()[i]; }
};

// AnimationFileLookupSingleton::GetSubgraphFilenames (not in the shared symbol map)
const BSTArray<BSFixedString>& AnimationFileLookupSingleton_GetBehaviorProjectFilenames(const BSFixedString&);

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x1407fecd0
bool QueueAnimationsForProject(const char* pBehaviorProjectPath,
                              BShkbHkxDB::QueuedHandles& arHandleQueue,
                              BSFixedString& arProjectName)
{
    arHandleQueue.AddRequest(pBehaviorProjectPath, false, BShkbHkxDBUtils_QProjecthkxDBDataName());

    BSStaticStringT<260> projectName;
    BSStaticStringT<260> projectPath;
    BSStaticStringT<260> fileInProjectToLoad;
    BSStaticStringT<260> normFileInProjectToLoad;
    if (!FilePathUtilities::SplitPath(pBehaviorProjectPath, projectPath, projectName) ||
        !FilePathUtilities::SplitExt(projectName, projectName, fileInProjectToLoad))
        return false;

    arProjectName = BSFixedString(projectName);
    const BSTArray<BSFixedString>& rprojectFileA = AnimationFileLookupSingleton_GetBehaviorProjectFilenames(arProjectName);
    for (uint32_t uifile = 0; uifile < rprojectFileA.size; ++uifile) {
        const char* filename = rprojectFileA[uifile].QString();
        if (FilePathUtilities::Join(projectPath, filename, fileInProjectToLoad)) {
            if (!FilePathUtilities::NormPath(fileInProjectToLoad, normFileInProjectToLoad, true))
                normFileInProjectToLoad.Set(fileInProjectToLoad, 0);
            arHandleQueue.AddRequest(normFileInProjectToLoad, false, BShkbHkxDBUtils::QhkxDBDataName());
        }
    }
    return true;
}
}
}   // namespace ns_AnimationSystemUtils_QueueAnimationsForProject_AnimationSystemFileLoadUtils

// @f4 0x1407feeb0  shared/animation/AnimationSystemFileLoadUtils.cpp:107
namespace ns_AnimationSystemUtils_TESModelAndAnimationHandles_DoOnCollectionFinished {
extern void BSFixedString_ctor(BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);
extern const char* BSFixedString_QString(const BSFixedString*);
class LocalFixedString : public BSFixedString {
public:
    LocalFixedString() { BSFixedString_ctor(this); }
    ~LocalFixedString() { BSFixedString_dtor(this); }
};
enum IO_TASK_PRIORITY {};
class QueuedFile {
public:
    virtual ~QueuedFile();
    uint64_t iKey;
    char schedulingLinks[0x20];
    long iRefCount;
    char collectionState[0x88-0x34];
    void QueueMe();
};
namespace BShkbHkxDB {
class QueuedHandles : public QueuedFile {
public:
    char animationRequests[0xe0-sizeof(QueuedFile)];
    QueuedHandles(IO_TASK_PRIORITY, QueuedFile*);
    void SetCallback(void*, void (*)(void*));
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
}
template<class T> class BSAutoQueuedResourceCollection {
public:
    T* spCollection;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
    BSAutoQueuedResourceCollection(QueuedFile* file, IO_TASK_PRIORITY p)
        : spCollection(0), pParent(file), ePriority(p) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spCollection) {
            spCollection->QueueMe();
            T* queued = spCollection;
            if (queued) {
                long refs = _InterlockedDecrement(&queued->iRefCount);
                if (!refs) delete queued;
            }
        }
    }
    T* operator->() {
        if (!spCollection) {
            T* fresh = new T(ePriority, pParent);
            if (fresh != spCollection) {
                T* old = spCollection;
                if (fresh) _InterlockedIncrement(&fresh->iRefCount);
                spCollection = fresh;
                if (old) {
                    long refs = _InterlockedDecrement(&old->iRefCount);
                    if (!refs) delete old;
                }
            }
        }
        return spCollection;
    }
};
namespace TESModelDB {
struct Resource {
    char NameID[12];
    volatile unsigned Ctrl;
    char streamAndArguments[16];
    NiPointer<NiNode> Data;
    bool IsLoaded() const {
        unsigned state = Ctrl & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};
class TESQueuedHandles : public QueuedFile {
public:
    struct HandleEntry { Resource* model; char requestData[16]; };
    unsigned capacity : 31;
    unsigned localStorage : 1;
    union { HandleEntry local[2]; HandleEntry* heap; };
    unsigned count;
    char requestState[12];
    __forceinline HandleEntry* Entries() { return localStorage ? local : heap; }
};
}
namespace AnimationSystemUtils {
bool RetrieveBehaviorGraphDataFrom3D(const NiAVObject&, const char*, BSFixedString&);
bool QueueAnimationsForProject(const char*, BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>&, BSFixedString&);
class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {
    void* pArg;
    void (*pCallback)(void*);
    protected:
    virtual void DoOnCollectionFinished();
};

// src: PC_PDB_2019 0x1407feeb0
void TESModelAndAnimationHandles::DoOnCollectionFinished() {
    BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> handleQueue(this, static_cast<IO_TASK_PRIORITY>(iKey >> 56));
    LocalFixedString behaviorGraphProjectPath, projectName;
    bool banimationsQueued = false;
    for (unsigned ui = 0; ui < count; ++ui) {
        TESModelDB::Resource* resource = Entries()[ui].model;
        if (resource && resource->IsLoaded() && Entries()[ui].model->Data &&
            RetrieveBehaviorGraphDataFrom3D(*Entries()[ui].model->Data, 0, behaviorGraphProjectPath)) {
            banimationsQueued = QueueAnimationsForProject(BSFixedString_QString(&behaviorGraphProjectPath), handleQueue, projectName) || banimationsQueued;
        }
    }
    if (banimationsQueued) handleQueue->SetCallback(pArg, pCallback);
    else if (pCallback && pArg) pCallback(pArg);
}
}
}   // namespace ns_AnimationSystemUtils_TESModelAndAnimationHandles_DoOnCollectionFinished
