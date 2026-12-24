// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSExtraData.h"
#include "TESForm.h"

// @f4 0x1403530f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_8cecbd2a_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class TBO_InstanceData;
enum ENUM_FORM_ID : int;
enum SEX : int;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    uint64_t uiUnknown08;   // meaning unknown
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// shared/formcomponents/ikeywordformbase.h: only the slot this function calls is named.
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();   // slot 0 (+0x0)
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // slot 1 (+0x8)
};


// The reference keeps its keyword interface at +0x50, behind TESForm, BSHandleRefObject, three event sinks and
// IAnimationGraphManagerHolder.
class TESObjectREFR
{
public:
    char cBases[0x50];                  // TESForm .. IAnimationGraphManagerHolder
    IKeywordFormBase KeywordBase;       // +0x50
};

class TESModel : public BaseFormComponent
{
public:
    virtual unsigned int GetFormComponentType() const;   // slot 1
    virtual void InitializeDataComponent();               // slot 2
    virtual void ClearDataComponent();                    // slot 3
    virtual void InitComponent(TESForm* apForm);          // slot 4
    virtual void CopyComponent(BaseFormComponent* apComponent, TESForm* apForm);   // slot 5
    virtual void CopyComponent(BaseFormComponent* apComponent);                    // slot 6
    virtual const char* GetModel();                       // slot 7
    char cData[0x28];
};

class TESRace : public TESForm
{
public:
    char cComponents[0x2c8];            // +0x020
    TESModel BehaviorGraph[2];          // +0x2e8, one per sex
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();

    char cComponents[0x140];            // +0x020: TESActorBase components up to BGSKeywordForm
    IKeywordFormBase KeywordBase;       // +0x160: BGSKeywordForm's keyword interface
    char cKeywords[0x50];               // +0x168
    TESRace* pFormRace;                 // +0x1b8
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        char cData[0x110];
        uint32_t uiFlags;               // +0x110
    };

    char cComponents[0x138];          // +0x020: TESBoundObject .. BGSBlockBashData, BGSKeywordForm's base
    IKeywordFormBase KeywordBase;     // +0x158: BGSKeywordForm's keyword interface
    char cKeywords[0x38];             // +0x160
    InstanceData WeaponData;          // +0x198
};

extern BGSKeyword* WeaponRequiresMods_pForm;

struct SubgraphIdentifier
{
    uint64_t uiHash;
};
void SubgraphIdentifier_ctor_void(SubgraphIdentifier* apIdentifier);   // SubgraphIdentifier::SubgraphIdentifier

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apName, SubgraphIdentifier& arID);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    template <class U>
    uint32_t Add(U aItem)
    {
        Functor functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }

    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

struct BSTObjectArenaScrapAlloc;
template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy
{
public:
    bool SetAtIfNotPresentImpl(const Key& aKey, const Value& aValue);
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role : int {};
};

namespace InteractionUtils
{
    bool CollectQualifyingSubgraphsForRace(const TESRace& arRace, BGSAnimationSubGraphDataSingleton::Role aeRole,
        bool abFlag, const IKeywordFormBase* apKeywordForm, const BSScrapArray<const IKeywordFormBase*>& arKeywords,
        BSScrapArray<SubgraphIdentifier>& arSubgraphs);
}

// Finds the NPC that carries the weapon.
class WeaponOwnerMatch
{
public:
    WeaponOwnerMatch(TESNPC*& arpNPC, TESForm*& arpWeapon) : rpNPC(arpNPC), rpWeapon(arpWeapon) {}

    TESNPC*& rpNPC;
    TESForm*& rpWeapon;
};

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // TESDataHandler::pinstanceS

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_ea9bc667c51182e4de43315833dfad0c
{
    bool& rbChanged;
    BSTScrapSet<SubgraphIdentifier>& rSubgraphSet;
};
void BSTArray_ForEach_lambda_ea9bc667(BSScrapArray<SubgraphIdentifier>& arArray, const lambda_ea9bc667c51182e4de43315833dfad0c& arFunc);

struct lambda_8cecbd2a3fd2a78540b1ac5b6725bfef
{
    BSScrapArray<SubgraphIdentifier>& rSubgraphs;
    bool& rbChanged;
    BSTScrapSet<SubgraphIdentifier>& rSubgraphSet;

    BSContainer::ForEachResult operator()(TESForm* apWeaponForm) const;
};

// src: PC_PDB_2019 0x1403530f0
BSContainer::ForEachResult lambda_8cecbd2a3fd2a78540b1ac5b6725bfef::operator()(TESForm* apWeaponForm) const
{
    if (apWeaponForm && apWeaponForm->cFormType == 0x2b) {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(apWeaponForm);
        if (!pWeapon->KeywordBase.HasKeyword(WeaponRequiresMods_pForm, 0) && !static_cast<bool>((pWeapon->WeaponData.uiFlags >> 6) & 1)) {
            TESNPC* pnpc = 0;
            const IKeywordFormBase* pKeywordSource;
            bool bUsePlayer = !(pWeapon->WeaponData.uiFlags & 0x100000);
            if (bUsePlayer) {
                pnpc = static_cast<TESNPC*>(TESForm::GetFormByNumericID(7));
                TESObjectREFR* pPlayerRef = reinterpret_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(0x14));
                pKeywordSource = pPlayerRef ? &pPlayerRef->KeywordBase : 0;
            } else {
                BSTSingletonSDMBase_pinstanceS_17->ForEachFormOfType(static_cast<ENUM_FORM_ID>(0x2d), WeaponOwnerMatch(pnpc, apWeaponForm));
                pKeywordSource = pnpc ? &pnpc->KeywordBase : 0;
            }

            BSScrapArray<const IKeywordFormBase*> targetA(1);
            targetA.Add(&pWeapon->KeywordBase);

            SubgraphIdentifier identifier;
            SubgraphIdentifier_ctor_void(&identifier);
            if (pnpc && pnpc->pFormRace && pKeywordSource) {
                if (InteractionUtils::CollectQualifyingSubgraphsForRace(*pnpc->pFormRace,
                        static_cast<BGSAnimationSubGraphDataSingleton::Role>(1), false, pKeywordSource, targetA, rSubgraphs)) {
                    lambda_ea9bc667c51182e4de43315833dfad0c kFunc = { rbChanged, rSubgraphSet };
                    BSTArray_ForEach_lambda_ea9bc667(rSubgraphs, kFunc);
                } else {
                    TESRace* pRace = pnpc->pFormRace;
                    if (BSSubBehaviorUtils::CreateID(pRace->BehaviorGraph[pnpc->GetSex()].GetModel(), identifier))
                        rbChanged = rSubgraphSet.kTree.SetAtIfNotPresentImpl(identifier, identifier) || rbChanged;
                }
            }
            rSubgraphs.Clear();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_8cecbd2a_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140355ed0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9_TESBoundObject_bool {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSDataBufferHeapAllocator;
template <int N, class Allocator> class BSTDataBuffer {
  struct Header {
    unsigned bytes : 24;
    unsigned kind : 8;
  };

public:
  char *pBuffer;
  unsigned uiSize;
  template <class T> __forceinline void find(unsigned kind, const T *&data, unsigned &count) const {
    if (pBuffer) {
      const Header *entry = reinterpret_cast<const Header *>(pBuffer + uiSize);
      if (entry) {
        unsigned offset = 0;
        for (unsigned i = 0; i < N; ++i, ++entry) {
          if (entry->kind == kind) {
            data = reinterpret_cast<const T *>(pBuffer + offset);
            count = entry->bytes / sizeof(T);
            return;
          }
          if (entry->kind == 255)
            break;
          offset += entry->bytes;
        }
      }
    }
    data = 0;
    count = 0;
  }
};

namespace BGSMod {
namespace Property {
enum Operation { Set, Multiply, Add, All };
struct Mod {
  unsigned __int64 Data;
  unsigned uiTarget : 11;
  unsigned eOp : 2;
  unsigned eType : 3;
  short sStep;
};
} // namespace Property
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
  __forceinline const Property::Mod *PropertyMods(unsigned &arCount) const {
    const Property::Mod *data;
    find(1, data, arCount);
    return data;
  }
  template <class Visitor> __forceinline int ForEachPropertyMod(const Visitor &visitor) const {
    unsigned count;
    const Property::Mod *mods = PropertyMods(count);
    int result = 1;
    for (unsigned j = 0; result == 1 && j < count; ++j)
      result = visitor(mods[j]);
    return result;
  }
};
namespace Template {
class Item {
public:
  char fullName[16];
  Container properties;
};
} // namespace Template
namespace Attachment {
class Mod : public TESForm {
public:
  char nameDescriptionAndModel[104];
  Container properties;
  char attachmentsAndKeywords[42];
  unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
  char cPriority;
  __forceinline bool isCollection() const { return ((iFormFlags >> 7) & 1) != 0; }
};
} // namespace Attachment
} // namespace BGSMod

class BGSObjectInstanceExtra : public BSExtraData {
public:
  const BSTDataBuffer<1, BSDataBufferHeapAllocator> *pValues;
  unsigned short usItemIndex;
  template <class Callback> void ForEachModIndexData(const Callback &callback) const;
  template <class Visitor> void ForEachMod(const Visitor &visitor) const;
  template <class Visitor>
  void ForEachAttachmentIndexAndRank(const Visitor &visitor, bool abIgnoreCollections) const;
  template <class Visitor>
  void ForEachObjectModPropertyModAndRank(const Visitor &arFunctor, const TESBoundObject *apObject,
                                          bool abInOpOrder) const;
};

namespace BGSMod {
struct ObjectIndexData {
  unsigned uiObjectID;
  unsigned char ucIndex, ucRank, bDisabled;
};
} // namespace BGSMod
class PriorityArray : public BSTArray<char, BSScrapArrayAllocator> {
public:
  void reserve(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, count, sizeof(char));
  }
  void addZero() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned i = AddUninitialized(functor, capacity, sizeof(char));
    new (static_cast<char *>(data) + i) char();
  }
  PriorityArray() {
    reserve(32);
    addZero();
  }
  __forceinline ~PriorityArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct ModPriorityCollector {
  PriorityArray &priorities;
};
struct PriorityVisit {
  const bool &ignoreCollections;
  const ModPriorityCollector &collector;
};
struct IndexVisit {
  const PriorityVisit &visit;
};

// These calls pass the instance or item as the first argument and return an item pointer.
extern const BGSMod::Template::Item *BGSObjectInstanceExtra_GetItem(const BGSObjectInstanceExtra *, const TESBoundObject &);
extern const BGSMod::Template::Item *BGSMod_Template_Item_GetParentItem(const BGSMod::Template::Item *);
extern BGSMod::Attachment::Mod *BGSObjectInstanceExtra_GetModFromID(unsigned);
// The callback argument points to a capture that refers to the priority visitor.
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(const BGSObjectInstanceExtra *, const IndexVisit &);
struct PropertyVisitor;
// The property callback receives the captured filter, operation flags, object, mod and rank by reference.
extern int BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(const BGSMod::Container *, const PropertyVisitor &);

class TESObjectWEAP {
public:
  struct InstanceData;
};
struct WeaponPropertyVisitor {
  TESObjectWEAP::InstanceData *&instance;
  const TESBoundObject *&object;
  typedef void (*Apply)(TESObjectWEAP::InstanceData &, const BGSMod::Property::Mod &, const TESBoundObject *,
                        unsigned char);
  struct Definition {
    Apply pSetFunc;
    const void *pGetFunc;
    const char *pName;
    const void *pDisplayName;
    const void *pDisplayScale;
    bool bHigherIsBad;
  };
  void operator()(const BGSMod::Property::Mod &property, const BGSMod::Attachment::Mod *mod,
                  unsigned char rank) const;
};
extern const WeaponPropertyVisitor::Definition BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];
__forceinline void WeaponPropertyVisitor::operator()(const BGSMod::Property::Mod &property,
                                                     const BGSMod::Attachment::Mod *mod,
                                                     unsigned char rank) const {
  if (mod && mod->cTargetFormType && mod->cTargetFormType != 43)
    return;
  unsigned target = property.uiTarget;
  if (target < 95) {
    Apply apply = BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[target].pSetFunc;
    if (apply)
      apply(*instance, property, object, rank);
  }
}

using namespace BGSMod;
struct PropertyVisitor {
  Property::Operation &efilter;
  bool &bfoundmul;
  bool &bfoundadd;
  const WeaponPropertyVisitor &arFunctor;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  PropertyVisitor(Property::Operation &filter, bool &add, bool &mul, const WeaponPropertyVisitor &apply,
                  Attachment::Mod *&mod, unsigned char &rank)
      : efilter(filter), bfoundmul(mul), bfoundadd(add), arFunctor(apply), pcurrentmod(mod),
        ccurrentrank(rank) {}
  __forceinline int operator()(const Property::Mod &prop) const {
    if (efilter != Property::All) {
      if (prop.eOp == Property::Multiply)
        bfoundmul = true;
      else if (prop.eOp == Property::Add)
        bfoundadd = true;
    }
    if (efilter == Property::All || prop.eOp == efilter)
      arFunctor(prop, pcurrentmod, ccurrentrank);
    return 1;
  }
};
struct RankedModVisitor {
  const bool &abInOpOrder;
  const char &cpri;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  const PropertyVisitor &propvisitor;
  RankedModVisitor(const bool &ordered, const char &priority, Attachment::Mod *&mod, unsigned char &rank,
                   PropertyVisitor &properties)
      : abInOpOrder(ordered), cpri(priority), pcurrentmod(mod), ccurrentrank(rank), propvisitor(properties) {}
  __forceinline int operator()(Attachment::Mod &mod, unsigned char rank) const {
    if (!abInOpOrder || mod.cPriority == cpri) {
      pcurrentmod = &mod;
      ccurrentrank = rank;
      BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(&mod.properties, propvisitor);
      pcurrentmod = 0;
      ccurrentrank = 1;
    }
    return 1;
  }
};

struct ModIndexVisitor {
  const bool &ignoreCollections;
  const RankedModVisitor &visitor;
  __forceinline int operator()(Attachment::Mod &mod, const ObjectIndexData &entry) const {
    if (!entry.bDisabled && (!ignoreCollections || !mod.isCollection()))
      return visitor(mod, entry.ucRank);
    return 1;
  }
};
template <class Callback>
__forceinline void BGSObjectInstanceExtra::ForEachModIndexData(const Callback &callback) const {
  if (pValues) {
    unsigned count;
    const ObjectIndexData *entries;
    pValues->find(0, entries, count);
    for (unsigned j = 0; j < count; ++j) {
      const ObjectIndexData &entry = entries[j];
      if (!callback(entry))
        break;
    }
  }
}
template <class Visitor> struct ModLookupVisitor {
  const Visitor &visitor;
  __forceinline int operator()(const ObjectIndexData &entry) const {
    Attachment::Mod *mod = BGSObjectInstanceExtra_GetModFromID(entry.uiObjectID);
    if (mod)
      return visitor(*mod, entry);
    return 1;
  }
};
template <class Visitor> __forceinline void BGSObjectInstanceExtra::ForEachMod(const Visitor &visitor) const {
  ModLookupVisitor<Visitor> findMod = {visitor};
  ForEachModIndexData(findMod);
}
template <class Visitor>
__forceinline void BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank(const Visitor &visitor,
                                                                         bool abIgnoreCollections) const {
  ModIndexVisitor callback = {abIgnoreCollections, visitor};
  ForEachMod(callback);
}

// The named visitor represents the caller's anonymous type. Its two captures supply the instance and base
// object. src: PC_PDB_2019 0x140355ed0
template <>
void BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank<WeaponPropertyVisitor>(
    const WeaponPropertyVisitor &arFunctor, const TESBoundObject *apObject, bool abInOpOrder) const {
  if (!pValues && usItemIndex == 0xffff)
    return;
  Attachment::Mod *pcurrentmod = 0;
  unsigned char ccurrentrank = 1;
  Property::Operation efilter = abInOpOrder ? Property::Set : Property::All;
  bool bfoundmul = false, bfoundadd = false;
  PropertyVisitor propvisitor(efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank);
  PriorityArray priorityA;
  if (abInOpOrder) {
    const bool ignoreCollections = true;
    ModPriorityCollector collector = {priorityA};
    PriorityVisit visit = {ignoreCollections, collector};
    IndexVisit indexVisit = {visit};
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(this, indexVisit);
  }
  for (unsigned i = 0; i < priorityA.size;) {
    char cpri = static_cast<const char *>(priorityA.data)[i++];
    efilter = abInOpOrder ? Property::Set : Property::All;
    for (unsigned pass = 0; pass < 3;) {
      if (apObject && cpri == 0) {
        for (const Template::Item *item = BGSObjectInstanceExtra_GetItem(this, *apObject); item; item = BGSMod_Template_Item_GetParentItem(item)) {
          item->properties.ForEachPropertyMod(propvisitor);
        }
      }
      RankedModVisitor visit(abInOpOrder, cpri, pcurrentmod, ccurrentrank, propvisitor);
      ForEachAttachmentIndexAndRank(visit, false);
      if (!abInOpOrder)
        break;
      ++pass;
      if (pass == 1 && !bfoundmul)
        ++pass;
      if (pass == 1)
        efilter = Property::Multiply;
      else if (pass == 2) {
        if (!bfoundadd)
          break;
        efilter = Property::Add;
      }
    }
  }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9_TESBoundObject_bool
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
