// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include "Actor.h"
#include "Setting.h"
#include <emmintrin.h>

// @f4 0x14003b5c0
namespace ns_BGSObjectInstanceExtra_ctor_BGSMod {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESForm;
class BGSKeyword;
class BSDataBufferHeapAllocator;
struct BSTObjectArenaScrapAlloc;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// A BSTTuple<BGSKeyword*, unsigned int>.  src: PC_PDB_2019 (element type)
struct Unknown_KeywordChance {
    BGSKeyword* first;
    uint32_t second;
};

// The level and keyword chances an instance is made for.  src: PC_PDB_2019 INSTANCE_FILTER, f4decomp_symbols.json
struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    const INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arOther);

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<Unknown_KeywordChance> KeywordChanceA;
};

// A data buffer.  src: PC_PDB_2019 BSTDataBuffer
template <int N, class Allocator>
class BSTDataBuffer {
public:
    void* pBuffer;
    uint32_t uiSize;
};

// An arena of objects.  src: PC_PDB_2019 BSTObjectArena
template <class T, class Allocator, unsigned int N>
class BSTObjectArena;

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t acEtype) : pNext(nullptr), usFlags(0), cEtype(acEtype) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// A form's name.  src: PC_PDB_2019 TESFullName
class TESFullName {
public:
    virtual ~TESFullName();

    void* sFullName;
};

namespace BGSMod {

namespace Attachment {

struct Instance;

}  // namespace Attachment

// A set of object modifications.  src: PC_PDB_2019 BGSMod::Container, f4decomp_symbols.json (MakeInstance)
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    static BSTDataBuffer<1, BSDataBufferHeapAllocator>* MakeInstance(const BSScrapArray<const Container*>& arContainers, BSTObjectArena<Attachment::Instance, BSTObjectArenaScrapAlloc, 32>* apArena, TESForm* apParentForm, const INSTANCE_FILTER& arFilter);
};

namespace Template {

class Items;

// One template of an object.  src: PC_PDB_2019 BGSMod::Template::Item
class Item : public TESFullName, public Container {
public:
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    uint8_t cLevelMax;
    uint8_t cKeywords;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// A BSTArray<Item*> on the heap allocator.
class Unknown_ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The templates of an object.  src: PC_PDB_2019 BGSMod::Template::Items
class Items {
public:
    virtual ~Items();

    Unknown_ItemArray ItemA;
};

}  // namespace Template

}  // namespace BGSMod

// Returns the parent of a template item.  src: f4decomp_symbols.json
void* LookupElement(void* apElement);

// The object modifications of an object instance.  src: PC_PDB_2019 BGSObjectInstanceExtra
class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra(const BGSMod::Template::Item* apItem, TESForm* apParentForm, const INSTANCE_FILTER* apFilter);
    virtual ~BGSObjectInstanceExtra();

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    uint16_t usItemIndex;
};

// Builds the instance data of a template item and its parents.  src: PC_PDB_2019 0x14003b5c0
BGSObjectInstanceExtra::BGSObjectInstanceExtra(const BGSMod::Template::Item* apItem, TESForm* apParentForm, const INSTANCE_FILTER* apFilter)
    : BSExtraData(0x35), pValues(nullptr), usItemIndex(0xffff)
{
    if (apItem) {
        INSTANCE_FILTER filter;
        if (apFilter) {
            filter = *apFilter;
        }
        uint16_t usIndex = 0xffff;
        BGSMod::Template::Items* pItems = apItem->pParentTemplate;
        if (pItems) {
            for (uint16_t i = 0; i < pItems->ItemA.size; ++i) {
                if (static_cast<BGSMod::Template::Item**>(pItems->ItemA.data)[i] == apItem) {
                    usIndex = i;
                    break;
                }
            }
        }
        usItemIndex = usIndex;
        BSScrapArray<const BGSMod::Container*> itemA;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &itemA;
        BSTArrayBase_InitialReserve(&itemA, functor, 16, sizeof(const BGSMod::Container*));
        do {
            if (filter.uiLevelOverride == 0 && (apItem->cLevelMin || apItem->cLevelMax)) {
                filter.uiLevelOverride = apItem->cLevelMin + (apItem->cLevelMax + apItem->cLevelMin) / 2;
            }
            if (!filter.cTierStartLevel) {
                filter.cTierStartLevel = apItem->cTierStartLevel;
            }
            if (!filter.cAltLevelsPerTier) {
                filter.cAltLevelsPerTier = apItem->cAltLevelsPerTier;
            }
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &itemA;
            uint32_t index = itemA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), itemA.uiAllocSize, sizeof(const BGSMod::Container*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                const BGSMod::Container** slot = static_cast<const BGSMod::Container**>(itemA.pBuffer) + index;
                if (slot) {
                    *slot = apItem;
                }
            }
            apItem = static_cast<const BGSMod::Template::Item*>(LookupElement(const_cast<BGSMod::Template::Item*>(apItem)));
        } while (apItem);
        pValues = BGSMod::Container::MakeInstance(itemA, nullptr, apParentForm, filter);
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ctor_BGSMod

// @f4 0x14003ce90
namespace ns_BGSObjectInstanceExtra_RemoveModsOnLimb {
class ActorValueInfo;
class BGSBodyPartData;
class NiNode;

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_NONE = -1
};
}

class BSFixedString
{
public:
    const char* data;
};

class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class NiNode : public NiAVObject
{
};

class NiTransform
{
public:
    NiTransform() : scale(1.0f) {}

    float rotate[12];
    float translate[3];
    float scale;
};

class BGSBodyPart
{
public:
    char pad00[0x48];
    BSFixedString partNode;
    char pad50[0x115 - 0x50];
    uint8_t limb;
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(const ActorValueInfo* actorValue) const;
};

class AIProcess
{
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class Actor
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual NiAVObject* Get3D(bool firstPerson);

    BGSBodyPartData* GetBodyPartData() const;
    void SetupDismembermentGoreTransform(const BGSBodyPart& bodyPart, const NiAVObject& node, float offset, NiTransform& transform);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM limb, NiAVObject* node, const NiTransform& transform);

    char pad008[0x300 - 0x8];
    AIProcess* currentProcess;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t initialCapacity)
    {
        BSTArrayBase_ctor(&static_cast<BSTArrayBase&>(*this));
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(&static_cast<BSTArrayBase&>(*this), functor, initialCapacity, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(&static_cast<BSTArrayBase&>(*this));
    }

    bool empty() const { return size == 0; }

    T* begin()
    {
        T* first = static_cast<T*>(this->data);
        if (!size) {
            first = 0;
        }
        return first;
    }
    T* end() { return !size ? 0 : static_cast<T*>(this->data) + size; }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& target) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t initialCapacity) : BSTArray<T, BSScrapArrayAllocator>(initialCapacity) {}
};

typedef BSScrapArray<const BGSMod::Attachment::Mod*> ModArray;

struct GatherLimbModsFunctor
{
    BGSBodyPart*& bodyPart;
    ModArray& mods;
};

struct HideModGeometryFunctor
{
    const BGSMod::Attachment::Mod*& mod;
};

bool NiNode_ForEachChild_lambda_26eedc1a(NiAVObject* root, GatherLimbModsFunctor& functor);
bool BSFadeNode_ForEachGeometry_lambda_6afe6ea4(NiAVObject* root, HideModGeometryFunctor& functor);

extern Actor* TESObjectREFR_pPlayerRefr;

class BGSObjectInstanceExtra
{
public:
    uint32_t RemoveMod(const BGSMod::Attachment::Mod* mod, uint8_t index);
    bool RemoveModsOnLimb(Actor& actor, const ActorValueInfo& limb, uint32_t& lastIndex, BSScrapArray<const BGSMod::Attachment::Mod*>* removedMods);
};

// src: PC_PDB_2019 0x14003ce90
bool BGSObjectInstanceExtra::RemoveModsOnLimb(Actor& actor, const ActorValueInfo& limb, uint32_t& lastIndex, BSScrapArray<const BGSMod::Attachment::Mod*>* removedMods)
{
    BGSBodyPartData* bodyPartData = actor.GetBodyPartData();
    if (bodyPartData) {
        BGSBodyPart* bodyPart = bodyPartData->GetBodyPart(&limb);
        if (bodyPart) {
            lastIndex = 0xFFFFFFFF;
            ModArray mods(32);
            NiAVObject* root = actor.Get3D(false);
            if (root && bodyPart) {
                GatherLimbModsFunctor gather = { bodyPart, mods };
                NiNode_ForEachChild_lambda_26eedc1a(root, gather);
            }
            if (!mods.empty()) {
                for (const BGSMod::Attachment::Mod* mod : mods) {
                    lastIndex = RemoveMod(mod, 0xFF);
                }
                if (&actor == TESObjectREFR_pPlayerRefr) {
                    root = actor.Get3D(true);
                    if (root) {
                        for (const BGSMod::Attachment::Mod* mod : mods) {
                            if (mod) {
                                HideModGeometryFunctor hide = { mod };
                                BSFadeNode_ForEachGeometry_lambda_6afe6ea4(root, hide);
                            }
                        }
                    }
                }
                NiAVObject* node = 0;
                if (root) {
                    node = root->GetObjectByName(bodyPart->partNode);
                }
                if (!node && actor.currentProcess) {
                    node = actor.currentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(bodyPart->limb));
                }
                if (node) {
                    NiTransform transform;
                    actor.SetupDismembermentGoreTransform(*bodyPart, *node, 0.0f, transform);
                    actor.ExplodeLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(bodyPart->limb), node, transform);
                }
                if (removedMods) {
                    mods.CopyTo(*removedMods);
                }
            }
            return mods.size > 0;
        }
    }
    return false;
}
}   // namespace ns_BGSObjectInstanceExtra_RemoveModsOnLimb

// @f4 0x14003d120
namespace ns_BGSObjectInstanceExtra_UpdateLimbSubsegmentDamage {
class Actor;
class ActorValueInfo;
class AIProcess;
class BGSArtObject;
class BGSExplosion;
class BGSKeyword;
class NiAVObject;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;
class TESRace;
class ScrapHeap;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class TESForm {
public:
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint16_t formFlags;
    uint8_t formType;
};

class BGSKeyword : public TESForm {};

class BSFixedString {
public:
    const char* text;
};

struct NiPoint3 {
    NiPoint3() {}
    explicit NiPoint3(__m128 v) : x(v.m128_f32[0]), y(v.m128_f32[1]), z(v.m128_f32[2]) {}

    float x, y, z;
};

struct NiMatrix3 {
    NiMatrix3() {}
    NiMatrix3(__m128 x, __m128 y, __m128 z) {
        entries[0][0] = x.m128_f32[0];
        entries[0][1] = x.m128_f32[1];
        entries[0][2] = x.m128_f32[2];
        entries[0][3] = x.m128_f32[3];
        entries[1][0] = y.m128_f32[0];
        entries[1][1] = y.m128_f32[1];
        entries[1][2] = y.m128_f32[2];
        entries[1][3] = y.m128_f32[3];
        entries[2][0] = z.m128_f32[0];
        entries[2][1] = z.m128_f32[1];
        entries[2][2] = z.m128_f32[2];
        entries[2][3] = z.m128_f32[3];
    }

    float entries[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};

struct __declspec(align(16)) NiWorldTransform {
    __m128 rotation[3];
    __m128 translation;
};

struct SegmentNodeData {
    uint8_t localData[0x70];
    NiWorldTransform world;
};

struct NiAVObjectVTable {
    void* inherited[0x170 / sizeof(void*)];
    NiAVObject* (*GetObjectByName)(NiAVObject*, const BSFixedString&);
};

class NiAVObject {
public:
    NiAVObjectVTable* vtable;

    NiAVObject* GetObjectByName(const BSFixedString& name) { return vtable->GetObjectByName(this, name); }
};

class NiNode : public NiAVObject {};

class NiExtraData {
public:
    uint8_t extraData[0x20];
    SegmentNodeData* transforms;
};

class BGSBodyPart {
public:
    uint8_t partData[0x48];
    BSFixedString nodeName;
    uint8_t fxData[0xb8];
    BGSArtObject* crippleArt;
    uint8_t goreData[5];
    uint8_t limb;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(const ActorValueInfo*) const;
};

class AIProcess {
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM) const;
};

class TESRace {
public:
    BGSExplosion* GetSubsegmentExplosion() const;
};

struct KeywordForm;
struct KeywordFormVTable {
    void* inherited;
    bool (*HasKeyword)(const KeywordForm*, const BGSKeyword*, const void*);
};

struct KeywordForm {
    KeywordFormVTable* vtable;
    bool HasKeyword(const BGSKeyword* keyword) const { return vtable->HasKeyword(this, keyword, nullptr); }
};

struct ReferenceVTable {
    void* inherited[0x458 / sizeof(void*)];
    NiAVObject* (*Get3D)(const TESObjectREFR*, bool);
    void* between[5];
    TESRace* (*GetRace)(const TESObjectREFR*);
};

class TESObjectREFR {
public:
    ReferenceVTable* vtable;
    uint8_t formData[0x48];
    KeywordForm keywords;
    uint8_t referenceData[0x60];
    TESObjectCELL* parentCell;

    NiAVObject* Get3D(bool firstPerson) const { return vtable->Get3D(this, firstPerson); }
    TESRace* GetRace() const { return vtable->GetRace(this); }
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
    void SetupDismembermentGoreTransform(const BGSBodyPart&, const NiAVObject&, float, NiTransform&);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM, NiAVObject*, const NiTransform&);

    uint8_t actorState[0x210];
    uint32_t actorFlags;
    bool ExcludesLimbDamage() const { return (static_cast<uint8_t>(actorFlags >> 26) & 1) != 0; }
    uint8_t processState[0x2c];
    AIProcess* currentProcess;
};

class ProcessLists {
public:
    void FinishModelEffect(TESObjectREFR*, BGSArtObject*);
};

struct __declspec(align(16)) SpawnExplosionData {
    SpawnExplosionData(BGSExplosion* explosion,
        __m128 translation, __m128 rowX, __m128 rowY, __m128 rowZ)
        : explosion(explosion), target(nullptr), weapon(nullptr),
          handles(_mm_setzero_si128()), position(translation), rotation(rowX, rowY, rowZ) {}

    BGSExplosion* explosion;
    TESObjectCELL* cell;
    TESObjectREFR* source;
    TESObjectREFR* target;
    TESObjectREFR* owner;
    void* weapon;
    __m128i handles;
    NiPoint3 position;
    __declspec(align(16)) NiMatrix3 rotation;
    float scale;
};

class Explosion {
public:
    static Explosion* SpawnExplosion(SpawnExplosionData&);
};

namespace BSRandom {
float Float0To1();
}

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {};
}
}

struct LimbSubsegmentDamage {
    const BGSMod::Attachment::Mod* mod;
    const NiExtraData* segmentData;
    bool enabled;
    bool wasEnabled;
    bool lostSegment;
    bool matchedData;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSScrapArray {
public:
    BSScrapArray() : allocator() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* data() const { return static_cast<T*>(allocator.data); }
    uint32_t size() const { return base.size; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ModIndexData {
    uint32_t formID;
    uint8_t attachIndex;
    uint8_t rank;
    bool damaged;
    uint8_t flags;
};

struct ObjectInstanceData {
    struct Section {
        union {
            uint32_t sizeAndType;
            struct {
                uint8_t size[3];
                uint8_t type;
            };
        };
    };

    uint8_t* data;
    uint32_t size;

    uint32_t GetModData(ModIndexData*& mods) const {
        if (data) {
            const Section* sections = reinterpret_cast<const Section*>(data + size);
            if (sections) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 1; ++i) {
                    const Section& section = sections[i];
                    if (section.type == 0) {
                        mods = reinterpret_cast<ModIndexData*>(data + offset);
                        return (section.sizeAndType >> 3) & 0x1fffff;
                    }
                    if (section.type == 0xff)
                        break;
                    offset += section.sizeAndType & 0xffffff;
                }
            }
        }
        mods = nullptr;
        return 0;
    }
};

struct SetModDamage {
    const uint32_t& formID;
    const bool& damaged;
};

class BGSObjectInstanceExtra {
public:
    bool UpdateLimbSubsegmentDamage(Actor&, const ActorValueInfo&, float, float);

private:
    uint8_t extraData[0x18];
    ObjectInstanceData* instanceData;
};

extern "C" void DoUpdate_BSScrapArray(BSScrapArray<LimbSubsegmentDamage>&, const NiAVObject&, const BGSBodyPart&, float);
extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89(BGSObjectInstanceExtra*, const SetModDamage&);
extern "C" TESForm* ActorPreventSubsegmentDamage_DO_pForm;
extern "C" TESForm* ActorAllowSubsegmentDamage_DO_pForm;
extern "C" BGSExplosion* SubsegmentDefaultExplosion_pForm;
extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern SettingT<GameSettingCollection> iPartialCrippleAV;

inline BGSKeyword* AsKeyword(TESForm* form) {
    return form && form->formType == 4 ? static_cast<BGSKeyword*>(form) : nullptr;
}

// src: PC_PDB_2019 0x14003d120
bool BGSObjectInstanceExtra::UpdateLimbSubsegmentDamage(Actor& actor, const ActorValueInfo& actorValue, float previousValue, float value) {
    bool changed = false;
    const BGSKeyword* exclusionKeyword = AsKeyword(ActorPreventSubsegmentDamage_DO_pForm);
    const BGSKeyword* inclusionKeyword = AsKeyword(ActorAllowSubsegmentDamage_DO_pForm);
    if (actor.keywords.HasKeyword(inclusionKeyword) ||
        (!actor.ExcludesLimbDamage() && !actor.keywords.HasKeyword(exclusionKeyword))) {
        NiAVObject* const model = actor.Get3D(false);
        if (model) {
            BSScrapArray<LimbSubsegmentDamage> updates;
            BGSBodyPartData* bodyParts = actor.GetBodyPartData();
            if (bodyParts) {
                BGSBodyPart* part = bodyParts->GetBodyPart(&actorValue);
                if (part) {
                    DoUpdate_BSScrapArray(updates, *model, *part, value);
                    if (previousValue > value) {
                        const float threshold = static_cast<float>(iPartialCrippleAV.uValue.u);
                        if (previousValue > threshold && !(value > threshold)) {
                            NiAVObject* limbNode = model->GetObjectByName(part->nodeName);
                            if (!limbNode && actor.currentProcess) {
                                limbNode = actor.currentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->limb));
                            }
                            if (limbNode) {
                                NiTransform transform;
                                actor.SetupDismembermentGoreTransform(*part, *limbNode, 0.0f, transform);
                                actor.ExplodeLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->limb), limbNode, transform);
                            }
                        }
                    } else {
                        const float threshold = static_cast<float>(iPartialCrippleAV.uValue.u);
                        if (!(previousValue > threshold) && value > threshold && part->crippleArt) {
                            BSTSingletonSDMBase_pinstanceS_ProcessLists->FinishModelEffect(&actor, part->crippleArt);
                        }
                    }

                    LimbSubsegmentDamage* const data = updates.data();
                    const uint32_t count = updates.size();
                    const NiExtraData* explosionSegment = nullptr;
                    const LimbSubsegmentDamage* begin = !count ? nullptr : data;
                    const LimbSubsegmentDamage* end = !count ? nullptr : data + count;
                    if (begin != end) {
                        bool damaged;
                        uint32_t formID;
                        const SetModDamage setDamage = {formID, damaged};
                        for (const LimbSubsegmentDamage* entry = begin; entry != end; ++entry) {
                            const LimbSubsegmentDamage& update = *entry;
                            if (update.lostSegment) {
                                if (!explosionSegment)
                                    explosionSegment = update.segmentData;
                                else if (!(BSRandom::Float0To1() >= 0.5f))
                                    explosionSegment = update.segmentData;
                            }
                            const BGSMod::Attachment::Mod* mod = update.mod;
                            damaged = false;
                            formID = mod->formID;
                            const bool wasEnabled = update.wasEnabled;
                            if (wasEnabled && !update.enabled) {
                                damaged = true;
                                changed = true;
                                if (instanceData) {
                                    ModIndexData* mod;
                                    const uint32_t modCount = instanceData->GetModData(mod);
                                    for (uint32_t i = 0; i < modCount; ++i, ++mod) {
                                        if (mod->formID == formID) {
                                            mod->damaged = damaged;
                                            break;
                                        }
                                    }
                                }
                            } else if (!update.wasEnabled && update.enabled) {
                                changed = true;
                                BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89(this, setDamage);
                            }
                        }
                    }

                    if (explosionSegment && actor.parentCell) {
                        const NiWorldTransform& world = explosionSegment->transforms->world;
                        const __m128 rowX = world.rotation[0];
                        const __m128 rowY = world.rotation[1];
                        const __m128 rowZ = world.rotation[2];
                        const __m128 position = world.translation;
                        BGSExplosion* explosion = actor.GetRace()->GetSubsegmentExplosion();
                        TESObjectCELL* const cell = actor.parentCell;
                        SpawnExplosionData spawn(explosion ? explosion : SubsegmentDefaultExplosion_pForm, position, rowX, rowY, rowZ);
                        spawn.scale = 1.0f;
                        spawn.cell = cell;
                        spawn.owner = &actor;
                        spawn.source = &actor;
                        Explosion::SpawnExplosion(spawn);
                    }
                }
            }
        }
    }
    return changed;
}
}   // namespace ns_BGSObjectInstanceExtra_UpdateLimbSubsegmentDamage
