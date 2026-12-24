// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "Setting.h"

// @f4 0x140199410
namespace ns_InteractionUtils_CollectActionIdlesAndInteractionData {
class BSFixedString {
public:
  ~BSFixedString() throw();
  const char *data;
};

class BSScrapArrayAllocator {
public:
  BSScrapArrayAllocator() throw() : pScrapHeap(0), data(0), capacity(0) {}
  void Deallocate() throw();
  void *pScrapHeap;
  void *data;
  unsigned int capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray(unsigned int auiReserveSize) throw() {
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(T));
  }
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) throw() {
    T *item = static_cast<T *>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
      item->~T();
  }
  ~BSScrapArray() throw() {
    if (data) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct SubgraphIdentifier {
  unsigned __int64 identifier;
};
struct BGSBehaviorRootData {
  BSFixedString BehaviorRootFilename;
  BSFixedString BehaviorRootName;
  SubgraphIdentifier Identifier;
  bool bActive;
};
struct CollectQualifyingIdlesHelperData {
  void *pIdle;
  BSFixedString First;
  BSFixedString Second;
  void *pExtra;
};
namespace InteractionUtils {
struct InteractionData;
}

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags, formID;
};
class TESRace : public TESForm {};
class TESObjectREFR {
public:
  virtual void v000() const;
  virtual void v001() const;
  virtual void v002() const;
  virtual void v003() const;
  virtual void v004() const;
  virtual void v005() const;
  virtual void v006() const;
  virtual void v007() const;
  virtual void v008() const;
  virtual void v009() const;
  virtual void v00a() const;
  virtual void v00b() const;
  virtual void v00c() const;
  virtual void v00d() const;
  virtual void v00e() const;
  virtual void v00f() const;
  virtual void v010() const;
  virtual void v011() const;
  virtual void v012() const;
  virtual void v013() const;
  virtual void v014() const;
  virtual void v015() const;
  virtual void v016() const;
  virtual void v017() const;
  virtual void v018() const;
  virtual void v019() const;
  virtual void v01a() const;
  virtual void v01b() const;
  virtual void v01c() const;
  virtual void v01d() const;
  virtual void v01e() const;
  virtual void v01f() const;
  virtual void v020() const;
  virtual void v021() const;
  virtual void v022() const;
  virtual void v023() const;
  virtual void v024() const;
  virtual void v025() const;
  virtual void v026() const;
  virtual void v027() const;
  virtual void v028() const;
  virtual void v029() const;
  virtual void v02a() const;
  virtual void v02b() const;
  virtual void v02c() const;
  virtual void v02d() const;
  virtual void v02e() const;
  virtual void v02f() const;
  virtual void v030() const;
  virtual void v031() const;
  virtual void v032() const;
  virtual void v033() const;
  virtual void v034() const;
  virtual void v035() const;
  virtual void v036() const;
  virtual void v037() const;
  virtual void v038() const;
  virtual void v039() const;
  virtual void v03a() const;
  virtual void v03b() const;
  virtual void v03c() const;
  virtual void v03d() const;
  virtual void v03e() const;
  virtual void v03f() const;
  virtual void v040() const;
  virtual void v041() const;
  virtual void v042() const;
  virtual void v043() const;
  virtual void v044() const;
  virtual void v045() const;
  virtual void v046() const;
  virtual void v047() const;
  virtual void v048() const;
  virtual void v049() const;
  virtual void v04a() const;
  virtual void v04b() const;
  virtual void v04c() const;
  virtual void v04d() const;
  virtual void v04e() const;
  virtual void v04f() const;
  virtual void v050() const;
  virtual void v051() const;
  virtual void v052() const;
  virtual void v053() const;
  virtual void v054() const;
  virtual void v055() const;
  virtual void v056() const;
  virtual void v057() const;
  virtual void v058() const;
  virtual void v059() const;
  virtual void v05a() const;
  virtual void v05b() const;
  virtual void v05c() const;
  virtual void v05d() const;
  virtual void v05e() const;
  virtual void v05f() const;
  virtual void v060() const;
  virtual void v061() const;
  virtual void v062() const;
  virtual void v063() const;
  virtual void v064() const;
  virtual void v065() const;
  virtual void v066() const;
  virtual void v067() const;
  virtual void v068() const;
  virtual void v069() const;
  virtual void v06a() const;
  virtual void v06b() const;
  virtual void v06c() const;
  virtual void v06d() const;
  virtual void v06e() const;
  virtual void v06f() const;
  virtual void v070() const;
  virtual void v071() const;
  virtual void v072() const;
  virtual void v073() const;
  virtual void v074() const;
  virtual void v075() const;
  virtual void v076() const;
  virtual void v077() const;
  virtual void v078() const;
  virtual void v079() const;
  virtual void v07a() const;
  virtual void v07b() const;
  virtual void v07c() const;
  virtual void v07d() const;
  virtual void v07e() const;
  virtual void v07f() const;
  virtual void v080() const;
  virtual void v081() const;
  virtual void v082() const;
  virtual void v083() const;
  virtual void v084() const;
  virtual void v085() const;
  virtual void v086() const;
  virtual void v087() const;
  virtual void v088() const;
  virtual void v089() const;
  virtual void v08a() const;
  virtual void v08b() const;
  virtual void v08c() const;
  virtual void v08d() const;
  virtual void v08e() const;
  virtual void v08f() const;
  virtual void v090() const;
  virtual TESRace *GetVisualsRace() const throw();
  virtual void v092() const;
  virtual void v093() const;
  virtual void v094() const;
  virtual void v095() const;
  virtual void v096() const;
  virtual bool GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> &arBehaviorRoots) const throw();
};
enum DEFAULT_OBJECT : int {};
struct EVENT_COLLECT_FILTER;

extern bool CollectQualifyingIdlesForBehaviors_BGSInteractionUtils(const BSScrapArray<BGSBehaviorRootData> &arRootA, const unsigned int &arRaceIDC, DEFAULT_OBJECT eAction, const TESObjectREFR *apActionRef, const TESObjectREFR *apActivatedRef, const EVENT_COLLECT_FILTER *apFilter, bool abIgnoreConditionsC, BSScrapArray<CollectQualifyingIdlesHelperData> &arIdleA) throw();
extern bool CreateInteractionDataForIdles_BGSInteractionUtils(const BSScrapArray<CollectQualifyingIdlesHelperData> &arIdleA, BSScrapArray<InteractionUtils::InteractionData> &arEntryDataA) throw();

namespace InteractionUtils {
bool CollectActionIdlesAndInteractionData(const TESObjectREFR &arActorC, const TESObjectREFR *apTargetRefrC, unsigned int auiAction, bool abOnlyCollectActiveRoots, BSScrapArray<InteractionData> &arIdleDataA);

// src: PC_PDB_2019 0x140199410
bool CollectActionIdlesAndInteractionData(const TESObjectREFR &arActorC, const TESObjectREFR *apTargetRefrC, unsigned int auiAction, bool abOnlyCollectActiveRoots, BSScrapArray<InteractionData> &arIdleDataA) {
  bool bresult = false;
  BSScrapArray<BGSBehaviorRootData> rootDataA(16);
  BSScrapArray<CollectQualifyingIdlesHelperData> idleDataA(32);
  TESRace *prace = arActorC.GetVisualsRace();
  if (arActorC.GetBehaviorRootData(abOnlyCollectActiveRoots, rootDataA) && prace) {
    unsigned int uiRaceID = prace->formID;
    if (CollectQualifyingIdlesForBehaviors_BGSInteractionUtils(rootDataA, uiRaceID, static_cast<DEFAULT_OBJECT>(auiAction), &arActorC, apTargetRefrC, 0, false, idleDataA))
      bresult = CreateInteractionDataForIdles_BGSInteractionUtils(idleDataA, arIdleDataA);
  }
  return bresult;
}
}
}   // namespace ns_InteractionUtils_CollectActionIdlesAndInteractionData

// @f4 0x140199b60
namespace ns_InteractionUtils_GetInteractionDataForIdle {
// src: PC_PDB_2019 0x140199b60

extern "C" {
    void BSTArrayBase_ctor(void* arrayBase);
    bool BSTArrayBase_InitialReserve(void* arrayBase, void const* functor, uint32_t count, uint32_t itemSize);
    bool BSTArrayBase_SetAllocSize(void* arrayBase, void const* functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
    void BSTArrayBase_dtor(void* arrayBase);
    bool CreateInteractionDataForIdles_BGSInteractionUtils(void const* interactionIdleA, void* arIdleDataA);
}

class TESIdleForm;

class BSFixedString {
public:
    void* pData;
    ~BSFixedString();
};

struct SubgraphIdentifier {
    void* pData;
};

struct BGSBehaviorRootData {
    BSFixedString str0;
    BSFixedString str8;
    SubgraphIdentifier subGraphId;
    bool bFlag;
};

struct CollectQualifyingIdlesHelperData {
    SubgraphIdentifier subGraphId;
    BSFixedString str08;
    BSFixedString str10;
    const TESIdleForm* pIdle;
};

namespace InteractionUtils {
    struct InteractionData {
        char pad[0x38];
    };
}

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;

    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}
    void Deallocate();
};

template <class T>
class BSTArrayIterator {
public:
    T* ptr;
    BSTArrayIterator(T* p = 0) : ptr(p) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    BSTArrayIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const BSTArrayIterator& o) const { return ptr != o.ptr; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t a_capacity = 0) {
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this));
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(this), &functor, a_capacity, sizeof(T));
    }

    ~BSTArray() {
        if (this->data) {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    }

    void DestructItems(uint32_t a_start, uint32_t a_count) {
        T* p = (T*)this->data + a_start;
        for (uint32_t i = 0; i < a_count; ++i) {
            p[i].~T();
        }
    }
    void Reserve(uint32_t a_count) {
        if (this->size + a_count > this->capacity) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            BSTArrayBase_SetAllocSize(static_cast<BSTArrayBase*>(this), &functor, this->capacity, this->size + a_count, sizeof(T));
        }
    }

    T* begin() {
        T* p = (T*)this->data;
        if (this->size == 0) {
            p = 0;
        }
        return p;
    }

    T* end() {
        if (!this->size) {
            return 0;
        }
        return (T*)this->data + this->size;
    }

    const T* begin() const {
        const T* p = (const T*)this->data;
        if (this->size == 0) {
            p = 0;
        }
        return p;
    }

    const T* end() const {
        if (!this->size) {
            return 0;
        }
        return (const T*)this->data + this->size;
    }

    template <class A1, class A2, class A3, class A4>
    uint32_t Add(A1&& a1, A2&& a2, A3&& a3, A4&& a4);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t a_capacity = 0) : BSTArray<T, BSScrapArrayAllocator>(a_capacity) {}
};

class TESObjectREFR {
public:
    virtual void dummy_0();
    virtual void dummy_1();
    virtual void dummy_2();
    virtual void dummy_3();
    virtual void dummy_4();
    virtual void dummy_5();
    virtual void dummy_6();
    virtual void dummy_7();
    virtual void dummy_8();
    virtual void dummy_9();
    virtual void dummy_10();
    virtual void dummy_11();
    virtual void dummy_12();
    virtual void dummy_13();
    virtual void dummy_14();
    virtual void dummy_15();
    virtual void dummy_16();
    virtual void dummy_17();
    virtual void dummy_18();
    virtual void dummy_19();
    virtual void dummy_20();
    virtual void dummy_21();
    virtual void dummy_22();
    virtual void dummy_23();
    virtual void dummy_24();
    virtual void dummy_25();
    virtual void dummy_26();
    virtual void dummy_27();
    virtual void dummy_28();
    virtual void dummy_29();
    virtual void dummy_30();
    virtual void dummy_31();
    virtual void dummy_32();
    virtual void dummy_33();
    virtual void dummy_34();
    virtual void dummy_35();
    virtual void dummy_36();
    virtual void dummy_37();
    virtual void dummy_38();
    virtual void dummy_39();
    virtual void dummy_40();
    virtual void dummy_41();
    virtual void dummy_42();
    virtual void dummy_43();
    virtual void dummy_44();
    virtual void dummy_45();
    virtual void dummy_46();
    virtual void dummy_47();
    virtual void dummy_48();
    virtual void dummy_49();
    virtual void dummy_50();
    virtual void dummy_51();
    virtual void dummy_52();
    virtual void dummy_53();
    virtual void dummy_54();
    virtual void dummy_55();
    virtual void dummy_56();
    virtual void dummy_57();
    virtual void dummy_58();
    virtual void dummy_59();
    virtual void dummy_60();
    virtual void dummy_61();
    virtual void dummy_62();
    virtual void dummy_63();
    virtual void dummy_64();
    virtual void dummy_65();
    virtual void dummy_66();
    virtual void dummy_67();
    virtual void dummy_68();
    virtual void dummy_69();
    virtual void dummy_70();
    virtual void dummy_71();
    virtual void dummy_72();
    virtual void dummy_73();
    virtual void dummy_74();
    virtual void dummy_75();
    virtual void dummy_76();
    virtual void dummy_77();
    virtual void dummy_78();
    virtual void dummy_79();
    virtual void dummy_80();
    virtual void dummy_81();
    virtual void dummy_82();
    virtual void dummy_83();
    virtual void dummy_84();
    virtual void dummy_85();
    virtual void dummy_86();
    virtual void dummy_87();
    virtual void dummy_88();
    virtual void dummy_89();
    virtual void dummy_90();
    virtual void dummy_91();
    virtual void dummy_92();
    virtual void dummy_93();
    virtual void dummy_94();
    virtual void dummy_95();
    virtual void dummy_96();
    virtual void dummy_97();
    virtual void dummy_98();
    virtual void dummy_99();
    virtual void dummy_100();
    virtual void dummy_101();
    virtual void dummy_102();
    virtual void dummy_103();
    virtual void dummy_104();
    virtual void dummy_105();
    virtual void dummy_106();
    virtual void dummy_107();
    virtual void dummy_108();
    virtual void dummy_109();
    virtual void dummy_110();
    virtual void dummy_111();
    virtual void dummy_112();
    virtual void dummy_113();
    virtual void dummy_114();
    virtual void dummy_115();
    virtual void dummy_116();
    virtual void dummy_117();
    virtual void dummy_118();
    virtual void dummy_119();
    virtual void dummy_120();
    virtual void dummy_121();
    virtual void dummy_122();
    virtual void dummy_123();
    virtual void dummy_124();
    virtual void dummy_125();
    virtual void dummy_126();
    virtual void dummy_127();
    virtual void dummy_128();
    virtual void dummy_129();
    virtual void dummy_130();
    virtual void dummy_131();
    virtual void dummy_132();
    virtual void dummy_133();
    virtual void dummy_134();
    virtual void dummy_135();
    virtual void dummy_136();
    virtual void dummy_137();
    virtual void dummy_138();
    virtual void dummy_139();
    virtual void dummy_140();
    virtual void dummy_141();
    virtual void dummy_142();
    virtual void dummy_143();
    virtual void dummy_144();
    virtual void dummy_145();
    virtual void dummy_146();
    virtual void dummy_147();
    virtual void dummy_148();
    virtual void dummy_149();
    virtual void dummy_150();
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>&) const;
};

namespace InteractionUtils {
    bool GetInteractionDataForIdle(
        const TESObjectREFR& arActorC,
        const TESIdleForm& arIdleForm,
        const BSFixedString& arDynamicAnimationName,
        BSScrapArray<InteractionUtils::InteractionData>& arIdleDataA
    )
    {
        bool result = false;
        BSScrapArray<BGSBehaviorRootData> rootDataA(16);
        BSScrapArray<CollectQualifyingIdlesHelperData> interactionIdleA(32);

        if (arActorC.GetBehaviorRootData(true, rootDataA)) {
            for (const auto& rootData : rootDataA) {
                interactionIdleA.Add(arIdleForm, rootData.str8, arDynamicAnimationName, rootData.subGraphId);
            }

            arIdleDataA.Reserve(interactionIdleA.size);
            result = CreateInteractionDataForIdles_BGSInteractionUtils(&interactionIdleA, &arIdleDataA);
        }

        return result;
    }
}
}   // namespace ns_InteractionUtils_GetInteractionDataForIdle

// @f4 0x140199fd0
namespace ns_InteractionUtils_CollectCombatData_BGSInteractionUtils_2 {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiOldCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        T* pItems = (T*)pBuffer;
        if (pItems)
        {
            if (size) { uint64_t i = size; do { pItems->~T(); ++pItems; } while (--i); }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, uiBufferSize, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = &((T*)pBuffer)[uiIndex];
            new (pItem) T(arItem);
        }
    }

    void reserve(uint32_t auiCount)
    {
        if (auiCount > uiBufferSize)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            BSTArrayBase_SetAllocSize(this, functor, uiBufferSize, auiCount, sizeof(T));
        }
    }
};

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

class TESRace;
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

struct Unknown_SubGraphArray;
struct Unknown_RootArray;

bool CreateIdleRootArray(const TESRace& arRace, SEX aeSex, const Unknown_SubGraphArray& arSubGraphs, Unknown_RootArray& arRoots);

struct IdleRootData
{
    BSFixedString strRoot;
    BSFixedString strProject;
    void* pData;
    uint64_t uiFlags;
};

class AnimationEventDataFunctor_IAnimationEventDataForEachFunctor_dtor
{
public:
    virtual void Visit();
    ~AnimationEventDataFunctor_IAnimationEventDataForEachFunctor_dtor();
};

class IAnimationEventDataForEachFunctor : public AnimationEventDataFunctor_IAnimationEventDataForEachFunctor_dtor
{

};

namespace AnimationEventLookupSingleton
{
    bool ForEachImportantEventData(const BSFixedString& arProject, IAnimationEventDataForEachFunctor& arFunctor);
}

namespace InteractionUtils
{
    struct InteractionCombatData
    {
        char pad00[0x28];
    };

    bool CollectCombatData(const TESRace& arRace, SEX aeSex, const SubgraphIdentifier& arIdentifierC, BSScrapArray<InteractionCombatData>& arCombatData);
}

struct InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor
{
    InteractionCombatDataCollectFunctor(void* const& apData, BSScrapArray<InteractionUtils::InteractionCombatData>& arCombatData)
        : pData(apData), pCombatData(&arCombatData), bFound(false) {}
    virtual void Visit();

    void* pData;
    BSScrapArray<InteractionUtils::InteractionCombatData>* pCombatData;
    bool bFound;
};

// src: PC_PDB_2019 0x140199fd0
bool InteractionUtils::CollectCombatData(const TESRace& arRace, SEX aeSex, const SubgraphIdentifier& arIdentifierC, BSScrapArray<InteractionCombatData>& arCombatData)
{
    bool bResult = false;
    BSScrapArray<SubgraphIdentifier> subGraphIDA(16);
    BSScrapArray<IdleRootData> rootDataA(16);
    subGraphIDA.push_back(arIdentifierC);
    if (CreateIdleRootArray(arRace, aeSex, (const Unknown_SubGraphArray&)subGraphIDA, (Unknown_RootArray&)rootDataA))
    {
        arCombatData.reserve(arCombatData.size + 32);
        for (uint32_t i = 0; i < rootDataA.size; ++i)
        {
            IdleRootData& rData = rootDataA[i];
            InteractionCombatDataCollectFunctor collectFunctor(rData.pData, arCombatData);
            AnimationEventLookupSingleton::ForEachImportantEventData(rData.strProject, collectFunctor);
            bResult = collectFunctor.bFound || bResult;
        }
    }
    return bResult;
}
}   // namespace ns_InteractionUtils_CollectCombatData_BGSInteractionUtils_2

// @f4 0x14019c380
namespace ns_CreateIdleRootArray {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString constructors and destructor)
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// src: f4decomp_symbols.json (BehaviorNameRemappingSingleton::GetRemappedBehaviorName)
namespace BehaviorNameRemappingSingleton {
bool GetRemappedBehaviorName(BSFixedString& arName);
}

// The id of an animation subgraph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// One behavior root to load.  src: PC_PDB_2019 BGSBehaviorRootData
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier, bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

class ScrapHeap;

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page;

    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

// The animation subgraph data of every race.  src: f4decomp_symbols.json (BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData)
class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t auiRaceID, const SubgraphIdentifier& arIdentifier, BSFixedString& arBehaviorRoot, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPaths) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_12;

// A race.  src: PC_PDB_2019 TESForm (iFormID at 0x14)
class TESRace {
public:
    void* vtable;
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

enum SEX {
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<SubgraphIdentifier>.
struct Unknown_SubGraphArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSScrapArray<BGSBehaviorRootData>.
struct Unknown_RootArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool GetBaseRootForRaceSex(const TESRace& arRace, SEX aeSex, Unknown_RootArray& arRootA);

// Adds the idle roots of the race's base graph and of each subgraph to arRootA; true when any was added.
// src: PC_PDB_2019 0x14019c380
bool CreateIdleRootArray(const TESRace& arRace, SEX aeSex, const Unknown_SubGraphArray& arSubGraphA, Unknown_RootArray& arRootA)
{
    bool result = GetBaseRootForRaceSex(arRace, aeSex, arRootA);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> animationPathA;
    for (uint32_t i = 0; i < arSubGraphA.base.size; ++i) {
        BSFixedString subBehaviorRoot;
        const SubgraphIdentifier* subGraphs = static_cast<const SubgraphIdentifier*>(arSubGraphA.allocator.data);
        if (BSTSingletonSDMBase_pinstanceS_12->RetrieveSubGraphData(arRace.iFormID, subGraphs[i], subBehaviorRoot, animationPathA)) {
            BSFixedString idleRootName(subBehaviorRoot);
            BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
            const SubgraphIdentifier* subGraphIds = static_cast<const SubgraphIdentifier*>(arSubGraphA.allocator.data);
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arRootA.allocator;
            uint32_t index = arRootA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arRootA.allocator.capacity, sizeof(BGSBehaviorRootData));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (static_cast<BGSBehaviorRootData*>(arRootA.allocator.data) + index) BGSBehaviorRootData(idleRootName, subBehaviorRoot, subGraphIds[i], false);
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_CreateIdleRootArray

// @f4 0x14019cba0
namespace ns_CreateRootIdleArray {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSStringPool {
struct Entry;
}

// A pooled string.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// Names a behavior subgraph.  src: PC_PDB_2019 (layout)
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// A behavior root to load.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier, bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// A BSScrapArray of behavior roots.  src: PC_PDB_2019 (BSScrapArray<BGSBehaviorRootData>)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void AddRoot(const BSFixedString& arRoot, SubgraphIdentifier aIdentifier, bool abFirstPerson)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSBehaviorRootData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            SubgraphIdentifier identifier = aIdentifier;
            new (static_cast<BGSBehaviorRootData*>(pBuffer) + index) BGSBehaviorRootData(arRoot, arRoot, identifier, abFirstPerson);
        }
    }
};

// CreateRootIdleArray (anonymous namespace): adds the project's behavior root, when there is one, and then the idle
// manager root.  src: PC_PDB_2019 0x14019cba0
void CreateRootIdleArray_BGSInteractionUtils(const char* apIdleManagerRootNameC, const char* apProjectBehaviorRootC, const SubgraphIdentifier& arIdentifierC, bool abFirstPersonC, Unknown_Array& arCreatedRootDataA)
{
    if (apProjectBehaviorRootC) {
        BSFixedString projectRoot(apProjectBehaviorRootC);
        arCreatedRootDataA.AddRoot(projectRoot, arIdentifierC, abFirstPersonC);
    }
    BSFixedString idleManagerRoot(apIdleManagerRootNameC);
    arCreatedRootDataA.AddRoot(idleManagerRoot, arIdentifierC, abFirstPersonC);
}
}   // namespace ns_CreateRootIdleArray

// @f4 0x14019e140
namespace ns_BSTArray_Add_BGSInteractionUtils {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class ClipGeneratorData;
class BoundAnimationData;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);

    const char* data;
};

namespace AnimationClipDataSingleton {

// The clip and animation data of one animation.  src: PC_PDB_2019 AnimationClipDataSingleton::AnimationClipData
struct AnimationClipData {
    AnimationClipData(const AnimationClipData& aRHS) : pClipData(aRHS.pClipData), pAnimData(aRHS.pAnimData) {}

    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
};

}

// Names a behaviour sub-graph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

namespace InteractionUtils {

// One animation usable in a combat interaction.  src: PC_PDB_2019 InteractionUtils::InteractionCombatData
struct InteractionCombatData {
    InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData& aClipData, const SubgraphIdentifier& aIdentifier,
                          const BSFixedString& aEventName, bool abMotionDriven)
        : ClipData(aClipData), Identifier(aIdentifier), EventName(aEventName), bMotionDriven(abMotionDriven)
    {
    }

    AnimationClipDataSingleton::AnimationClipData ClipData;
    SubgraphIdentifier Identifier;
    BSFixedString EventName;
    bool bMotionDriven;
};

}

static_assert(sizeof(InteractionUtils::InteractionCombatData) == 40, "InteractionCombatData");

// A BSScrapArray<InteractionUtils::InteractionCombatData>.
template <class T>
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x14019e140 (BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::Add)
    template <class A0, class A1, class A2, class A3>
    uint32_t BSTArray_Add_BGSInteractionUtils(A0 aP0, A1 aP1, A2 aP2, A3 aP3)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0, aP1, aP2, aP3);
        }
        return index;
    }
};

template uint32_t Unknown_Array<InteractionUtils::InteractionCombatData>::BSTArray_Add_BGSInteractionUtils<
    const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(
    const AnimationClipDataSingleton::AnimationClipData& aP0, const SubgraphIdentifier& aP1, const BSFixedString& aP2, bool aP3);
}   // namespace ns_BSTArray_Add_BGSInteractionUtils

// @f4 0x14019e200
namespace ns_BSTArray_Add_BGSInteractionUtils_2 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3, class A4>
    uint32_t Add(A1 first, A2 second, A3 third, A4 fourth);
};

class BSFixedString;
struct SubgraphIdentifier;

// src: PC_PDB_2019
struct BGSBehaviorRootData {
public:
    // src: PC_PDB_2019
    BGSBehaviorRootData(const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, bool);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 0x14019e200
template <>
template <>
uint32_t BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, const bool>(const BSFixedString& first, const BSFixedString& second, const SubgraphIdentifier& third, const bool fourth)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(first, second, third, fourth);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSInteractionUtils_2

// @f4 0x14019e340
namespace ns_BSTArray_Add_BGSInteractionUtils_4 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// Names a behavior subgraph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// A behavior graph root and the idle manager root that goes with it.  src: PC_PDB_2019 BGSBehaviorRootData
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier,
                        bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>.
    // src: PC_PDB_2019 0x14019e340
    uint32_t BSTArray_Add_BGSInteractionUtils_3(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3);

    void ConstructItem(uint32_t index, const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, bool aP3)
    {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
    }
};

uint32_t Unknown_Array::BSTArray_Add_BGSInteractionUtils_3(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        ConstructItem(index, aP0, aP1, aP2, aP3);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSInteractionUtils_4

// @f4 0x14019eb30
namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_2 {
class ScrapHeap;
class BSFixedString {
    const void* pData;
public:
    BSFixedString(const BSFixedString&);
};
struct SubgraphIdentifier { unsigned __int64 value; };
class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        const class ClipGeneratorData* pClipData;
        const class BoundAnimationData* pAnimData;
    };
};

namespace InteractionUtils {
struct InteractionCombatData {
    AnimationClipDataSingleton::AnimationClipData clip;
    SubgraphIdentifier subgraph;
    BSFixedString event;
    bool firstPerson;

    InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData& clipData,
                          const SubgraphIdentifier& id, const BSFixedString& eventName, bool first)
        : clip(clipData), subgraph(id), event(eventName), firstPerson(first) {}
};
}

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019eb30
void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::ConstructItems<
    const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(
    unsigned aiStartIndex, unsigned aiCount, const AnimationClipDataSingleton::AnimationClipData& aP0,
    const SubgraphIdentifier& aP1, const BSFixedString& aP2, bool aP3)
{
    InteractionUtils::InteractionCombatData* next = static_cast<InteractionUtils::InteractionCombatData*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InteractionUtils::InteractionCombatData(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_2

// @f4 0x14019ee20
namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_6 {
class TESIdleForm;
class ScrapHeap;
class BSFixedString {
    const void* pData;
public:
    BSFixedString(const BSFixedString&);
};
struct SubgraphIdentifier { unsigned __int64 value; };
struct CollectQualifyingIdlesHelperData {
    SubgraphIdentifier identifier;
    BSFixedString graph, event;
    const TESIdleForm* idle;
    CollectQualifyingIdlesHelperData(const TESIdleForm& form, const BSFixedString& graphName,
        const BSFixedString& eventName, const SubgraphIdentifier& id)
        : identifier(id), graph(graphName), event(eventName), idle(&form) {}
};

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019ee20
void BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::ConstructItems<
    const TESIdleForm&, const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&>(
    unsigned aiStartIndex, unsigned aiCount, const TESIdleForm& aP0,
    const BSFixedString& aP1, const BSFixedString& aP2, const SubgraphIdentifier& aP3)
{
    CollectQualifyingIdlesHelperData* next = static_cast<CollectQualifyingIdlesHelperData*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CollectQualifyingIdlesHelperData(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_6

// @f4 0x1401a1e60
namespace ns_BSTArray_DestructItems_BGSInteractionUtils_3 {
class ScrapHeap;
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class ClipGeneratorData;
class BoundAnimationData;
namespace AnimationSystemUtils {
    struct UtilsClipData;
}
extern void AnimationSystemUtils_UtilsClipData_dtor(AnimationSystemUtils::UtilsClipData*);
namespace AnimationSystemUtils {
    struct UtilsClipData {
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
        float playbackParameters[3];
        ~UtilsClipData() { AnimationSystemUtils_UtilsClipData_dtor(this); }
    };
}

class TESIdleForm;
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
struct SubgraphIdentifier { unsigned __int64 value; };
namespace InteractionUtils {
    struct InteractionData {
        BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator> clips;
        SubgraphIdentifier subgraph;
        BSFixedString event;
        const TESIdleForm* idle;
    };
}

template<class T, class Allocator>
// src: PC_PDB_2019 0x1401a1e60
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_DestructItems_BGSInteractionUtils_3

// @f4 0x142b594a0
namespace ns_atexit_fFurnitureCurbHeightPerc {
// src: PC_PDB_2019 0x1429aecb0: fFurnitureCurbHeightPerc. One definition, two functions: its dynamic initializer 0x1429aecb0 and its atexit
// destructor 0x142b594a0.
SettingT<GameSettingCollection> fFurnitureCurbHeightPerc("fFurnitureCurbHeightPerc", 0.1f);
}   // namespace ns_atexit_fFurnitureCurbHeightPerc

// @f4 0x142b594e0
namespace ns_atexit_fFurnitureUprightAngle {
// src: PC_PDB_2019 0x1429aed20: fFurnitureUprightAngle. One definition, two functions: its dynamic initializer 0x1429aed20 and its atexit
// destructor 0x142b594e0.
SettingT<GameSettingCollection> fFurnitureUprightAngle("fFurnitureUprightAngle", 10.0f);
}   // namespace ns_atexit_fFurnitureUprightAngle
