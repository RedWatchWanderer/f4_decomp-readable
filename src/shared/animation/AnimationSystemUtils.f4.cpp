// Functions of shared/animation/AnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1407ff8f0
namespace ns_AnimationSystemUtils_WillEventChangeState {
class BSFixedString;
struct BSAnimationGraphEvent;

template<class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace AnimationSystemUtils
{
    template<class Visitor> struct VisithkbGraphFunctor
    {
        Visitor& visitor;
    };
}

namespace AnimationSystemUtils
{
    struct WillEventChangeStateFunctor
    {
        WillEventChangeStateFunctor(const BSFixedString& name, bool& result) : eventName(name), changesState(result)
        {
            changesState = false;
        }
        const BSFixedString& eventName;
        bool& changesState;
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    // VisitActiveGraph instantiated with the Havok graph visitor adapter.
    void VisitActiveGraph(const AnimationSystemUtils::VisithkbGraphFunctor<AnimationSystemUtils::WillEventChangeStateFunctor>& visitor) const;
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { TESFileArray* array; };
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 0x1407ff8f0
    bool WillEventChangeState(const TESObjectREFR& ref, const BSFixedString& eventName)
    {
        bool changesState = false;
        IAnimationGraphManagerHolder::ManagerPtr manager;
        if (ref.GetAnimationGraphManager(manager)) {
            WillEventChangeStateFunctor check(eventName, changesState);
            VisithkbGraphFunctor<WillEventChangeStateFunctor> visitor = { check };
            manager->VisitActiveGraph(visitor);
        }
        return changesState;
    }
}
}   // namespace ns_AnimationSystemUtils_WillEventChangeState

// @f4 0x1407ffb70
namespace ns_AnimationSystemUtils_GetClipInfo {
struct SubgraphIdentifier {
    uint64_t identifier;
};

class ClipGeneratorData;
class BoundAnimationData;
class BSScrapArrayAllocator;

namespace AnimationGraphData {
struct WeightedClipData {
    SubgraphIdentifier subgraph;  // +0x00
    BSFixedString clipName;       // +0x08
    void* pClip;                  // +0x10
    float fWeight;                // +0x18
    float fUnk1c;                 // +0x1c
    float fLocalTime;             // +0x20
    float fDuration;              // +0x24
    uint64_t unk28;               // +0x28
};
}

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
};

// A paged arena: pages of N items linked through the pointer after the last item.
template <class T, class Alloc, uint32_t N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page* pNext;
    };

    class iterator {
    public:
        iterator(T* apItem, Page* apPage) : pItem(apItem), pPage(apPage) {}

        T& operator*() const { return *pItem; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++()
        {
            ++pItem;
            if (pItem >= pPage->items + N) {
                pPage = pPage->pNext;
                if (pPage) {
                    pItem = pPage->items;
                }
            }
            return *this;
        }

        T* pItem;
        Page* pPage;
    };

    BSTObjectArena()
        : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr),
          pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    iterator begin()
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    iterator end()
    {
        T* pos = pCurrAddPos;
        if (pCurr && pos >= pCurr->items + N && pCurr->pNext) {
            pos = pCurr->pNext->items;
        }
        return iterator(pos, nullptr);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

template <class T, class Alloc>
class BSTArray {
public:
    template <class A1, class A2, class A3, class A4, class A5>
    uint32_t Add(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5);

    void* pHeap;
    T* pData;
    uint32_t uiCapacity;
    BSTArrayBase base;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSAnimationGraphManager {
public:
    bool QueryAnimations(float afWeightThreshold,
                         BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arClipsA,
                         int aiGraphIndex) const;
};

class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        AnimationClipData() : pGeneratorData(nullptr), pBoundData(nullptr) {}

        const ClipGeneratorData* pGeneratorData;
        const BoundAnimationData* pBoundData;
    };

    bool GetClipInformation(const SubgraphIdentifier& arSubgraph, const BSFixedString& arClipName,
                            AnimationClipData& arData) const;
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_18;

namespace AnimationSystemUtils {
struct UtilsClipData;

// src: PC_PDB_2019 0x1407ffb70
bool GetClipInfo(const BSAnimationGraphManager& arGraphManagerToCheck, int aiGraphIndexToCheck,
                 BSScrapArray<UtilsClipData>& arClipData)
{
    bool result = false;
    BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> clipsA;
    if (arGraphManagerToCheck.QueryAnimations(0.0f, clipsA, aiGraphIndexToCheck)) {
        for (auto& clip : clipsA) {
            AnimationClipDataSingleton::AnimationClipData clipData;
            if (BSTSingletonSDMBase_pinstanceS_18->GetClipInformation(clip.subgraph, clip.clipName, clipData) && clipData.pBoundData &&
                clipData.pGeneratorData) {
                arClipData.Add(clipData.pGeneratorData, clipData.pBoundData, clip.fWeight, clip.fLocalTime,
                               clip.fDuration);
                result = true;
            }
        }
    }
    return result;
}
}
}   // namespace ns_AnimationSystemUtils_GetClipInfo

// @f4 0x140802140
namespace ns_AnimationSystemUtils_GetActiveContourFromHolder {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

struct SubgraphIdentifier {
    uint64_t value;
};
extern "C" void SubgraphIdentifier_ctor_void(SubgraphIdentifier*);

struct BSIntrusiveRefCounted {
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

class AnimationSpeedContour;
class AnimationSpeedInformation {
public:
    bool GetContourForStateMachine(const BSFixedString& stateMachine, BSTSmartPointer<AnimationSpeedContour>& contour) const;
};

namespace AnimationSpeedInformationSingleton {
    const AnimationSpeedInformation* GetSpeedInformationForSubgraph(const SubgraphIdentifier& subgraph);
}

namespace AnimationSystemUtils {
    struct GetContourInformationFunctor {
        bool& found;
        SubgraphIdentifier& subgraph;
        BSFixedString& stateMachine;
    };

    template <class Visitor> struct VisithkbGraphFunctor {
        Visitor& visitor;
    };
}

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSAnimationGraphEvent;

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
};

extern "C" void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641(
    const BSAnimationGraphManager*,
    const AnimationSystemUtils::VisithkbGraphFunctor<AnimationSystemUtils::GetContourInformationFunctor>&);

class IAnimationGraphManagerHolder {
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

namespace AnimationSystemUtils {
    inline bool GetContourInformation(const IAnimationGraphManagerHolder& holder, SubgraphIdentifier& subgraph,
                                      BSFixedString& stateMachine)
    {
        bool found = false;
        IAnimationGraphManagerHolder::ManagerPtr manager;
        if (holder.GetAnimationGraphManager(manager)) {
            SubgraphIdentifier defaultSubgraph;
            SubgraphIdentifier_ctor_void(&defaultSubgraph);
            BSFixedString defaultStateMachine;
            GetContourInformationFunctor getInfo = { found, subgraph, stateMachine };
            VisithkbGraphFunctor<GetContourInformationFunctor> visitor = { getInfo };
            BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641(manager.operator->(), visitor);
        }
        return found;
    }

    // src: PDB 1.10.155
    bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& holder,
                                    BSTSmartPointer<AnimationSpeedContour>& contour)
    {
        SubgraphIdentifier subgraph;
        SubgraphIdentifier_ctor_void(&subgraph);
        BSFixedString stateMachine;
        if (GetContourInformation(holder, subgraph, stateMachine)) {
            const AnimationSpeedInformation* info = AnimationSpeedInformationSingleton::GetSpeedInformationForSubgraph(subgraph);
            return info && info->GetContourForStateMachine(stateMachine, contour);
        }
        return false;
    }
}
}   // namespace ns_AnimationSystemUtils_GetActiveContourFromHolder

// @f4 0x1408022c0
namespace ns_AnimationSystemUtils_GetProjectFromForm {
class TESForm;

class TESFileContainer {
public:
    void* pFiles;   // meaning unknown
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t  cFormType;
};

class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;   // guess: name; returns the model path string
    static const char* GetModel(TESForm* apForm);
};

class BGSBehaviorGraphModel : public TESModel {
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;
    uint32_t QLength() const;
    const char* pData;
};

class TESNPC : public TESForm {
public:
    void GetBehaviorGraphName(BSFixedString& arName) const;
};

class FixedLengthMemoryManagementPol {};

template <typename T, int N, typename Pol>
class BSStringT {
public:
    BSStringT() : pString(0), uiLength(0) {}
    bool Set(const char* apSrc, size_t aSize);
    BSStringT& operator+=(const char* apSrc);

    char     acBuffer[N];   // fixed-length storage
    char*    pString;
    uint32_t uiLength;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
};

namespace FilePathUtilities {
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

class TESRace : public TESForm {
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    BGSBehaviorGraphModel kBehaviorGraph[2];   // guess: name; one per sex, the behavior project
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x1408022c0
bool GetProjectFromForm(const TESForm& arForm, BSStaticStringT<260>& arstrProject)
{
    enum FormType { kRACE = 0x11, kNPC_ = 0x2D };   // guess: names from the record signatures (ENUM_FORM_ID)
    FormType eType = static_cast<FormType>(arForm.cFormType);
    switch (eType) {
    case kNPC_: {
        BSFixedString cname;
        static_cast<const TESNPC&>(arForm).GetBehaviorGraphName(cname);
        arstrProject.Set(cname.QString(), 0);
        return cname.QLength() != 0;
    }
    case kRACE: {
        BSFixedString cname(static_cast<const TESRace&>(arForm).kBehaviorGraph[0].GetModel());
        arstrProject.Set(cname.QString(), 0);
        return cname.QLength() != 0;
    }
    default: {
        const char* pcModel = TESModel::GetModel(const_cast<TESForm*>(&arForm));
        BSStaticStringT<260> kExt;
        bool bFound = false;
        if (FilePathUtilities::SplitExt(pcModel, arstrProject, kExt)) {
            arstrProject += ".hkx";
            bFound = true;
        }
        return bFound;
    }
    }
}
}
}   // namespace ns_AnimationSystemUtils_GetProjectFromForm

// @f4 0x1408023d0
namespace ns_AnimationSystemUtils_GetPotentialFirstPersonProject {
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
class BSFixedString {
public:
  void *data;
  BSFixedString(const char *apString);
  ~BSFixedString();
  BSFixedString &operator=(BSFixedString &&aRhs);
};
extern bool FilePathUtilities_SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName,
                          BSStaticStringT<260> &arsFileName);
extern int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT<260> *self, const char *apFormat, ...);
extern bool FilePathUtilities_Join(const char *apDirPathStart, const char *apDirPathEnd,
                          BSStaticStringT<260> &arsReturnPath);
extern bool FilePathUtilities_NormPath(const char *apFilePath, BSStaticStringT<260> &arsNormPath,
                          bool abUseBackslashes);
extern const char *strPlayerCharacterBehavior1stPGraphName_uValue_str;
extern const char *strPlayerCharacterBehavior1stPGraphPathAddition_uValue_str;
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char *apRaceFormProject,
                                    BSFixedString &arFirstPersonProject);
}
// src: PC_PDB_2019 0x1408023d0
bool AnimationSystemUtils::GetPotentialFirstPersonProject(
    const char *apRaceFormProject, BSFixedString &arFirstPersonProject) {
  const char *suffix = strPlayerCharacterBehavior1stPGraphName_uValue_str;
  BSStaticStringT<260> filepath;
  BSStaticStringT<260> thirdPersonFilename;
  BSStaticStringT<260> temp;
  BSStaticStringT<260> graphName;
  bool result = false;
  if (strlen(apRaceFormProject) && suffix && strlen(suffix) &&
      FilePathUtilities_SplitPath(apRaceFormProject, filepath, thirdPersonFilename)) {
    if (FilePathUtilities_SplitPath(filepath.c_str(), temp, filepath)) {
      BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&graphName, "%s_%s", filepath.c_str(), suffix);
      if (FilePathUtilities_Join(temp.c_str(), filepath.c_str(), filepath) &&
          FilePathUtilities_Join(filepath.c_str(), strPlayerCharacterBehavior1stPGraphPathAddition_uValue_str, filepath) &&
          FilePathUtilities_Join(filepath.c_str(), graphName.c_str(), filepath) &&
          FilePathUtilities_NormPath(filepath.c_str(), filepath, true)) {
        arFirstPersonProject = BSFixedString(filepath.c_str());
        result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_AnimationSystemUtils_GetPotentialFirstPersonProject

// @f4 0x140802770
namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_char_BSFixedString {
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
class BSFixedString {
public:
  void *data;
  BSFixedString();
  BSFixedString(const char *apString);
  ~BSFixedString();
  const char *QString() const;
  BSFixedString &operator=(const char *apString);
};
namespace FilePathUtilities {
bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName);
bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension);
bool Join(const char *apDirPathStart, const char *apDirPathEnd, BSStaticStringT<260> &arsReturnPath);
}
namespace AnimationFileLookupSingleton {
bool GetProjectRootBehavior(const BSFixedString &arProject, BSFixedString &arRootBehavior);
}
namespace AnimationSystemUtils {
bool GetRootBehaviorFilenameFromProject(const char *apProjectFilename, BSFixedString &arFilePath);
}
// src: PC_PDB_2019 0x140802770
bool AnimationSystemUtils::GetRootBehaviorFilenameFromProject(const char *apProjectFilename,
                                                              BSFixedString &arFilePath) {
  BSStaticStringT<260> dirName;
  BSStaticStringT<260> fileName;
  BSStaticStringT<260> rootPath;
  bool result = false;
  if (FilePathUtilities::SplitPath(apProjectFilename, dirName, fileName)) {
    const char *pFile = fileName.c_str();
    const char *pDir = dirName.c_str();
    bool found = false;
    {
      BSStaticStringT<260> rootName;
      BSStaticStringT<260> extension;
      FilePathUtilities::SplitExt(pFile, rootName, extension);
      BSFixedString projectName(rootName.c_str());
      BSFixedString rootBehaviorName;
      if (AnimationFileLookupSingleton::GetProjectRootBehavior(projectName, rootBehaviorName)) {
        FilePathUtilities::Join(pDir, rootBehaviorName.QString(), rootPath);
        found = true;
      }
    }
    if (found) {
      arFilePath = rootPath.c_str();
      result = true;
    }
  }
  return result;
}
}   // namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_char_BSFixedString

// @f4 0x140802910
namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_char_char_BSStaticStringT_260 {
// src: PC_PDB_2019 0x140802910 (AnimationSystemUtils::GetRootBehaviorFilenameFromProject, Shared/Animation/AnimationSystemUtils.cpp)

extern const char string_2[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 00
};

// src: PC_PDB_2019 (BSStringT<char,260,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    const T* c_str() const { return pString ? pString : string_2; }

    T* pString;        // 108
    uint16_t sLen;     // 110
    uint16_t sMaxLen;  // 112
};

// src: PC_PDB_2019 (BSStaticStringT<N>, 280 bytes)
template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    void* pData;
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arsName, BSStaticStringT<260>& arsExtension);
    bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arsResult);
}

namespace AnimationFileLookupSingleton
{
    bool GetProjectRootBehavior(const BSFixedString& arProjectName, BSFixedString& arRootBehavior);
}

namespace AnimationSystemUtils
{
    bool GetRootBehaviorFilenameFromProject(const char* apRootDir, const char* apProjectFilename, BSStaticStringT<260>& arsFilePath);
}

bool AnimationSystemUtils::GetRootBehaviorFilenameFromProject(const char* apRootDir, const char* apProjectFilename, BSStaticStringT<260>& arsFilePath)
{
    BSStaticStringT<260> projectName;
    BSStaticStringT<260> extention;
    bool result = false;
    FilePathUtilities::SplitExt(apProjectFilename, projectName, extention);
    BSFixedString projectNameFixed(projectName.c_str());
    BSFixedString rootBehaviorName;
    if (AnimationFileLookupSingleton::GetProjectRootBehavior(projectNameFixed, rootBehaviorName)) {
        FilePathUtilities::Join(apRootDir, rootBehaviorName.QString(), arsFilePath);
        result = true;
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_char_char_BSStaticStringT_260

// @f4 0x140802a30
namespace ns_AnimationSystemUtils_IsActiveGraphInTransition {
struct RefObj
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ref
{
    Ref() throw() : ptr(0) {}
    ~Ref() throw()
    {
        RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    RefObj* ptr;
};

struct Functor
{
    uint8_t* flag;
};

void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils(RefObj* object, Functor* functor) throw();

class Source
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool Get(RefObj** out);
};

class Owner
{
public:
    uint8_t AnimationSystemUtils_IsActiveGraphInTransition();

    char pad00[0x48];
    Source source;    // 0x48
};

uint8_t Owner::AnimationSystemUtils_IsActiveGraphInTransition()
{
    uint8_t result = 0;
    Ref object;
    if (source.Get(&object.ptr))
    {
        Functor functor;
        uint8_t flag = result;
        functor.flag = &flag;
        BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils(object.ptr, &functor);
        result = flag;
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_IsActiveGraphInTransition

// @f4 0x140802eb0
namespace ns_AnimationSystemUtils_InitSDM {
// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the allocations of a scope under a memory context.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t context) : previousContext(etMemContextS_2) { etMemContextS_2 = context; }
    ~Unknown_ContextScope() { etMemContextS_2 = previousContext; }

    uint32_t previousContext;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.
// src: f4decomp_symbols.json
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The pooled string handle.  src: f4decomp_symbols.json (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The block of a BSTSmallArray: up to 32 bytes kept in place, more on the heap.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocator<32>)
class Unknown_Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        const char* localStrings[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTSmallArray of up to four strings kept in place.
class Unknown_Array {
public:
    uint32_t GetCapacity() const { return allocator.capacity & 0x7fffffff; }
    BSFixedString* GetData() { return static_cast<BSFixedString*>((allocator.capacity & 0x80000000) ? static_cast<void*>(&allocator.heap) : allocator.heap); }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BSFixedString* slot = GetData() + index;
            if (slot) {
                new (slot) BSFixedString(item);
            }
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The singletons the animation system sets up.  src: f4decomp_symbols.json (constructors)
class AnimationClipDataSingleton {
public:
    AnimationClipDataSingleton();
};
class BGSSynchronizedAnimationManager {
public:
    BGSSynchronizedAnimationManager();
};
class BGSGamebryoSequenceGeneratorHolderSingleton {
public:
    BGSGamebryoSequenceGeneratorHolderSingleton();
};
class BSLimbIKModifierUtility {
public:
    BSLimbIKModifierUtility();
};
class BGSAnimationSubGraphDataSingleton {
public:
    BGSAnimationSubGraphDataSingleton();
};
class BSiStateTaggingListenerSingleton {
public:
    BSiStateTaggingListenerSingleton();
};
class BSStateMachineCallbackSingleton {
public:
    BSStateMachineCallbackSingleton();
};

// src: f4decomp_symbols.json (the InitSDM functions)
namespace AnimationFileLookupSingleton {
    void InitSDM();
}
namespace AnimationEventLookupSingleton {
    void InitSDM();
}
namespace DynamicIdleDataSingleton {
    void InitSDM();
}
class BGSFootIkRaycastInterfaceDB {
public:
    static void InitSDM();
};
class BSBehaviorGraphSwapSingleton {
public:
    static void InitSDM();
};
class BSSubBehaviorGraphSingleton {
public:
    static void InitSDM();
};
namespace BSBehaviorGraphSwapUtils {
    void InitSDM();
}
namespace AnimationSpeedInformationConcreteClasses {
    void InitSDM();
}
namespace AnimationSpeedInformationSingleton {
    void InitSDM();
}
namespace AnimationStanceDataUtils {
    void InitSDM();
}
namespace AnimationStanceDataSingleton {
    void InitSDM();
}

// src: f4decomp_symbols.json
void SharedObject_EnsureCreated();
void BShkVisibilityControllerForceRef();

// src: f4decomp_symbols.json (hkbRagdollDriver::setPhysicsToAnimationScale)
class hkbRagdollDriver {
public:
    static void setPhysicsToAnimationScale(float scale);
};

// An event sent to an animation graph.  src: f4decomp_symbols.json (BSAnimationGraphEvent)
struct BSAnimationGraphEvent {
    BSFixedString name;
};

namespace AnimationSystemUtils {
    // src: f4decomp_symbols.json
    const BSAnimationGraphEvent& QMotionDrivenEvent();
    const BSAnimationGraphEvent& QAnimationDrivenEvent();
    const BSAnimationGraphEvent& QAllowRotationEvent();

    void InitSDM();
}

// The singleton instances and their storage.
extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_18;
extern AnimationClipDataSingleton BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_73;
extern BGSSynchronizedAnimationManager BSTSingletonSDMOpStaticBuffer_cBuffer_23;
extern BGSGamebryoSequenceGeneratorHolderSingleton* BSTSingletonSDMBase_pinstanceS_103;
extern BGSGamebryoSequenceGeneratorHolderSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_22;
extern BGSGamebryoSequenceGeneratorHolderSingleton* IGamebryoSequenceGeneratorHolderSingleton_pInstance;
extern BSLimbIKModifierUtility* BSTSingletonSDMBase_pinstanceS_104;
extern BSLimbIKModifierUtility BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer;
extern BSLimbIKModifierUtility* BSILimbIKModifierSingleton_pInstanceS;
extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_12;
extern BGSAnimationSubGraphDataSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_21;
extern BSiStateTaggingListenerSingleton* BSTSingletonSDMBase_pinstanceS_101;
extern BSiStateTaggingListenerSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_19;
extern BSiStateTaggingListenerSingleton* IiStateTaggingListenerSingleton_pInstance;
extern BSStateMachineCallbackSingleton* BSTSingletonSDMBase_pinstanceS_102;
extern BSStateMachineCallbackSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_20;
extern BSStateMachineCallbackSingleton* IStateMachineCallbackSingleton_pInstance;

// The physics-to-animation scale of ragdolls.
extern float fHk2BSScaleSC_AnimationSystemUtils;

// Animation graph event names, and the array they are collected in.
extern Unknown_Array SyncPointEventNames;
extern BSFixedString FixedStrings_strSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSyncFootRightEvent;
extern BSFixedString FixedStrings_strSecondSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSecondSyncFootRightEvent;

// Creates the singletons of the animation system, each under its own memory context, and collects the names of the
// animation graph events.
// src: PC_PDB_2019 0x140802eb0
void AnimationSystemUtils::InitSDM()
{
    {
        Unknown_ContextScope context(0x75);
        if (!BSTSingletonSDMBase_pinstanceS_18) {
            BSTSingletonSDMBase_pinstanceS_18 = new (&BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer) AnimationClipDataSingleton;
        }
    }
    {
        Unknown_ContextScope context(0x76);
        AnimationFileLookupSingleton::InitSDM();
    }
    {
        Unknown_ContextScope context(0x77);
        if (!BSTSingletonSDMBase_pinstanceS_73) {
            BSTSingletonSDMBase_pinstanceS_73 = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_23) BGSSynchronizedAnimationManager;
        }
    }
    {
        Unknown_ContextScope context(0x78);
        AnimationEventLookupSingleton::InitSDM();
        DynamicIdleDataSingleton::InitSDM();
    }
    Unknown_ContextScope context(0x73);
    if (!BSTSingletonSDMBase_pinstanceS_103) {
        BSTSingletonSDMBase_pinstanceS_103 = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_22) BGSGamebryoSequenceGeneratorHolderSingleton;
    }
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_103;
    BGSFootIkRaycastInterfaceDB::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_104) {
        BSTSingletonSDMBase_pinstanceS_104 = new (&BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer) BSLimbIKModifierUtility;
    }
    BSILimbIKModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_104;
    if (!BSTSingletonSDMBase_pinstanceS_12) {
        BSTSingletonSDMBase_pinstanceS_12 = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_21) BGSAnimationSubGraphDataSingleton;
    }
    SharedObject_EnsureCreated();
    BSBehaviorGraphSwapSingleton::InitSDM();
    BSSubBehaviorGraphSingleton::InitSDM();
    BSBehaviorGraphSwapUtils::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_101) {
        BSTSingletonSDMBase_pinstanceS_101 = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_19) BSiStateTaggingListenerSingleton;
    }
    IiStateTaggingListenerSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_101;
    AnimationSpeedInformationConcreteClasses::InitSDM();
    AnimationSpeedInformationSingleton::InitSDM();
    AnimationStanceDataUtils::InitSDM();
    AnimationStanceDataSingleton::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_102) {
        BSTSingletonSDMBase_pinstanceS_102 = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_20) BSStateMachineCallbackSingleton;
    }
    IStateMachineCallbackSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_102;
    BShkVisibilityControllerForceRef();
    hkbRagdollDriver::setPhysicsToAnimationScale(fHk2BSScaleSC_AnimationSystemUtils);
    QMotionDrivenEvent();
    QAnimationDrivenEvent();
    QAllowRotationEvent();
    SyncPointEventNames.Add(FixedStrings_strSyncFootLeftEvent);
    SyncPointEventNames.Add(FixedStrings_strSyncFootRightEvent);
    SyncPointEventNames.Add(FixedStrings_strSecondSyncFootLeftEvent);
    SyncPointEventNames.Add(FixedStrings_strSecondSyncFootRightEvent);
}
}   // namespace ns_AnimationSystemUtils_InitSDM

// @f4 0x140803b40
namespace ns_AnimationSystemUtils_IsAnimationSubGraphLoaded {
// src: PC_PDB_2019 0x140803b40
// bool AnimationSystemUtils::IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager>&,
// const BSTSmallArray<SubgraphHandle,2>&, const IO_TASK_PRIORITY&) (Shared/Animation/AnimationSystemUtils.cpp):
// true when there is nothing to check; otherwise asks every behaviour graph of the manager whether the sub-graphs
// are loaded (the query starts out true).

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool empty() const { return this->size == 0; }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    uint64_t uiHandle;
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
};

// The sub-behaviour "loaded" query (anonymous namespace in the original).
struct SubBehaviorLoadedQueryFunctor140803b40
{
    SubBehaviorLoadedQueryFunctor140803b40(const BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arHandles,
                                           const IO_TASK_PRIORITY& arePriority)
        : HandlesA(arHandles), ePriority(arePriority), bResult(true)
    {
    }

    BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> > HandlesA;   // 00
    IO_TASK_PRIORITY ePriority;                                            // 20
    bool bResult;                                                          // 24
};

// src: PC_PDB_2019 (AnimationSystemUtils::VisithkbGraphFunctor<F>)
template <class F>
struct VisithkbGraphFunctor
{
    F* pFunctor;
};

// src: PC_PDB_2019 (BSAnimationGraphManager)
class BSAnimationGraphManager
{
public:
    // ForEachAnimationGraph<VisithkbGraphFunctor<SubBehaviorLoadedQueryFunctor> >
    void ForEachAnimationGraph(VisithkbGraphFunctor<SubBehaviorLoadedQueryFunctor140803b40>& arFunctor);
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (AnimationSystemUtils)
namespace AnimationSystemUtils {

bool IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager,
                               const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA,
                               const IO_TASK_PRIORITY& arePriorityC)
{
    bool bLoaded = arSubGraphHandleA.empty();
    if (!bLoaded && arspGraphManager) {
        SubBehaviorLoadedQueryFunctor140803b40 query(arSubGraphHandleA, arePriorityC);
        VisithkbGraphFunctor<SubBehaviorLoadedQueryFunctor140803b40> visitor = { &query };
        arspGraphManager->ForEachAnimationGraph(visitor);
        bLoaded = query.bResult;
    }
    return bLoaded;
}

}   // namespace AnimationSystemUtils
}   // namespace ns_AnimationSystemUtils_IsAnimationSubGraphLoaded

// @f4 0x140803cc0
namespace ns_lambda_9f7e6d3f_operator_call {
class BSFixedString;
void BSFixedString_ctor_void(BSFixedString* str);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor_void(this); }
    ~BSFixedString();

    const char* data;
};

struct LookupResult
{
    void* first;
    void* second;
};

struct MatchedTarget
{
    void* first;
    void* second;
    float unk10;
    float unk14;
    uint32_t unk18;
};

struct TargetItem
{
    void* unk00;
    uint8_t keyData;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint32_t unk0C;
    uint8_t lookupData;
};

bool AnimationEventLookupSingleton_GetClipGeneratorForEvent(uint8_t* key, void* context, BSFixedString* name);
bool AnimationClipDataSingleton_GetClipInformation_AnimationClipDataSingleton(void* manager, uint8_t* data, BSFixedString* name, LookupResult* result);
extern void* BSTSingletonSDMBase_pinstanceS_18;

// Visitor capture: found flag, lookup context and the target to fill.
struct TargetVisitor
{
    bool* found;
    void* context;
    MatchedTarget* target;

    int lambda_9f7e6d3f_operator_call(TargetItem* item);
};

// Resolves the item's name and lookup data; on success fills the target and stops the visit.
int TargetVisitor::lambda_9f7e6d3f_operator_call(TargetItem* item)
{
    BSFixedString name;
    LookupResult result;
    result.first = 0;
    result.second = 0;
    *found = AnimationEventLookupSingleton_GetClipGeneratorForEvent(&item->keyData, context, &name) && AnimationClipDataSingleton_GetClipInformation_AnimationClipDataSingleton(BSTSingletonSDMBase_pinstanceS_18, &item->lookupData, &name, &result);
    if (*found)
    {
        target->first = result.first;
        target->second = result.second;
        target->unk14 = 1.0f;
        target->unk10 = 1.0f;
        target->unk18 = 0;
    }
    return *found ? 0 : 1;
}
}   // namespace ns_lambda_9f7e6d3f_operator_call

// @f4 0x140804da0
namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_GetSyncInfoFunctor {
extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_operator_call_AnimationSystemUtils(void* target, uint64_t* entry);

struct Owner_140804da0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804da0 {
    ContextScope_140804da0(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope_140804da0() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct Locker_140804da0 {
    Locker_140804da0(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_140804da0()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_GetSyncInfoFunctor(Owner_140804da0* self, void* target)
{
    ContextScope_140804da0 context(0x73);
    Locker_140804da0 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        AnimationSystemUtils_VisithkbGraphFunctor_operator_call_AnimationSystemUtils(target, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_GetSyncInfoFunctor

// @f4 0x140804e60
namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils {
extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_operator_call_AnimationSystemUtils_2(void* target, uint64_t* entry);

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils(Owner* self, void* target)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        AnimationSystemUtils_VisithkbGraphFunctor_operator_call_AnimationSystemUtils_2(target, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils

// @f4 0x140804f20
namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_2 {
extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_operator_call_AnimationSystemUtils_5(void* target, uint64_t* entry);

struct Owner_140804f20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804f20 {
    ContextScope_140804f20(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope_140804f20() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct Locker_140804f20 {
    Locker_140804f20(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_140804f20()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_2(Owner_140804f20* self, void* target)
{
    ContextScope_140804f20 context(0x73);
    Locker_140804f20 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        AnimationSystemUtils_VisithkbGraphFunctor_operator_call_AnimationSystemUtils_5(target, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_2

// @f4 0x140804fe0
namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641 {
extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call(void* target, uint64_t* entry);

struct Owner_140804fe0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804fe0 {
    ContextScope_140804fe0(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope_140804fe0() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct Locker_140804fe0 {
    Locker_140804fe0(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_140804fe0()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641(Owner_140804fe0* self, void* target)
{
    ContextScope_140804fe0 context(0x73);
    Locker_140804fe0 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call(target, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641

// @f4 0x140806170
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_Add {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<32 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140806170
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32 >>::Add(const BSFixedString& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x142a6c200
namespace ns_init_strPlayerCharacterBehavior1stPGraphName {
// src: PC_PDB_2019 0x142a6c200: strPlayerCharacterBehavior1stPGraphName. One definition, two functions: its dynamic initializer 0x142a6c200 and its atexit
// destructor 0x142bc2710.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation", "FirstPersonBase.hkx");
}   // namespace ns_init_strPlayerCharacterBehavior1stPGraphName

// @f4 0x142a6c260
namespace ns_init_strPlayerCharacterBehavior1stPGraphPathAddition {
// src: PC_PDB_2019 0x142a6c260: strPlayerCharacterBehavior1stPGraphPathAddition. One definition, two functions: its dynamic initializer 0x142a6c260 and its atexit
// destructor 0x142bc2750.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation", "_1stPerson\\");
}   // namespace ns_init_strPlayerCharacterBehavior1stPGraphPathAddition

// @f4 0x142bc2710
namespace ns_atexit_strPlayerCharacterBehavior1stPGraphName {
// src: PC_PDB_2019 0x142a6c200: strPlayerCharacterBehavior1stPGraphName. One definition, two functions: its dynamic initializer 0x142a6c200 and its atexit
// destructor 0x142bc2710.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation", "FirstPersonBase.hkx");
}   // namespace ns_atexit_strPlayerCharacterBehavior1stPGraphName

// @f4 0x142bc2750
namespace ns_atexit_strPlayerCharacterBehavior1stPGraphPathAddition {
// src: PC_PDB_2019 0x142a6c260: strPlayerCharacterBehavior1stPGraphPathAddition. One definition, two functions: its dynamic initializer 0x142a6c260 and its atexit
// destructor 0x142bc2750.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation", "_1stPerson\\");
}   // namespace ns_atexit_strPlayerCharacterBehavior1stPGraphPathAddition
