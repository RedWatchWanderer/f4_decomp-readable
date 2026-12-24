// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiAVObject.h"

// @f4 0x1409cf570
namespace ns_PowerArmor_SyncFurnitureVisualsToInventory {
class BGSInventoryItem;
class BSExtraData;
class BSReadWriteLock;
class BSScrapArrayAllocator;
class BaseExtraList;
class MemoryManager;
class NiAVObject;
class NiUpdateData;
class TESContainer;
class TESObjectREFR;
extern void TESObjectREFR_AddTemporaryInventoryItem(TESObjectREFR *self, class BGSInventoryItem & arItem);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern class BSExtraData * BaseExtraList_GetExtraData(BaseExtraList const *self, unsigned char acType);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void * arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern bool BaseExtraList_RemoveExtra_uchar(BaseExtraList *self, unsigned char acType);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern class BSExtraData * BaseExtraList_AddExtra(BaseExtraList *self, class BSExtraData * apExtra);
extern class TESContainer * TESObjectREFR_HasContainer(TESObjectREFR const *self);
extern class BGSInventoryItem & BGSInventoryItem_GetScratchItem();
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData & arData);
class BSReadWriteLock { public: unsigned state[2]; };
struct ReadGuard {
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& r) : lock(&r) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};
struct WriteGuard {
    BSReadWriteLock* lock;
    explicit WriteGuard(BSReadWriteLock& r) : lock(&r) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteGuard() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
};
class BaseExtraList { public: void* entries[3]; };
struct ExtraDataList {
    void* references;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    BSExtraData* Get(unsigned char type) {
        ReadGuard read(ExtraRWLock);
        return BaseExtraList_GetExtraData(&ExtraData, type);
    }
    void Remove(unsigned char type) {
        WriteGuard write(ExtraRWLock);
        BaseExtraList_RemoveExtra_uchar(&ExtraData, type);
    }
    void Add(BSExtraData* extra) {
        WriteGuard write(ExtraRWLock);
        BaseExtraList_AddExtra(&ExtraData, extra);
    }
};
class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
};
class BGSObjectInstanceExtra : public BSExtraData {
public:
    void* pValues;
    unsigned short usItemIndex;
    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
};
class NiNode;
class NiAVObject {
public:
    struct Methods { void* base[4]; NiNode* (*IsNode)(NiAVObject*); } *methods;
    NiNode* IsNode() { return methods->IsNode(this); }
};
class NiNode : public NiAVObject {};
class NiUpdateData {
public:
    float time;
    void *parent, *camera;
    unsigned flags;
    NiUpdateData() : time(0), parent(0), camera(0), flags(0) {}
};
struct TESBoundObject {
    char formInfo[0x1a];
    unsigned char formType;
};
class BGSInventoryItem {
public:
    struct Stack {
        char references[0x10];
        Stack* spNextStack;
        ExtraDataList* spExtra;
        unsigned uiCount;
        unsigned short usFlags;
        bool TestFlag(unsigned bit) const { return ((usFlags >> bit) & 1) != 0; }
    };
    template<class F> void ForEachStack(const F& visit) {
        bool keepGoing = true;
        for (Stack* s = spStackData; keepGoing && s; s = s->spNextStack)
            keepGoing = visit(*s);
    }
    TESBoundObject* pObject;
    Stack* spStackData;
};
struct BGSInventoryList {
    char events[0x58];
    struct Items : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BGSInventoryItem* begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
        BGSInventoryItem* end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
        struct Iterator {
            BGSInventoryItem* ptr;
            explicit Iterator(BGSInventoryItem* p) : ptr(p) {}
            BGSInventoryItem& operator*() const { return *ptr; }
            void operator++() { ++ptr; }
            bool operator!=(const Iterator& other) const { return ptr != other.ptr; }
        };
    } DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};
class TESObjectREFR {
public:
    struct Methods { void* base[0x8c]; NiAVObject* (*Get3D)(TESObjectREFR*); } *methods;
    char referenceState[0xf0];
    BGSInventoryList* inventoryList;
    ExtraDataList* spExtraList;
    NiAVObject* Get3D() { return methods->Get3D(this); }
};
namespace BGSMod { namespace Attachment { class Mod; } }
typedef BGSMod::Attachment::Mod Mod;
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    Mod** pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
struct ScrapMods : BSScrapArrayAllocator, BSTArrayBase {
    ScrapMods() {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, &functor, 6, sizeof(Mod*));
    }
    ~ScrapMods() {
        if (pBuffer) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct CollectMods { ScrapMods& mods; explicit CollectMods(ScrapMods& m) : mods(m) {} };
struct VisitMod { bool& stop; const CollectMods& collect; VisitMod(bool& b, const CollectMods& c) : stop(b), collect(c) {} };
struct VisitMods { const VisitMod& visit; explicit VisitMods(const VisitMod& m) : visit(m) {} };
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(BGSObjectInstanceExtra*, const VisitMods&);
struct ModIterator {
    BGSMod::Attachment::Mod** ptr;
    explicit ModIterator(BGSMod::Attachment::Mod** p) : ptr(p) {}
    BGSMod::Attachment::Mod* operator*() const { return *ptr; }
    ModIterator& operator++() { ++ptr; return *this; }
    bool operator!=(BGSMod::Attachment::Mod** end) const { return ptr != end; }
};

struct RemoveVisual { NiNode*& root; };
extern int PowerArmor_lambda_c8558838_operator_call(const RemoveVisual&, Mod*);
static __forceinline void RemoveVisuals(NiNode* root, ScrapMods& amodsToRemove) {
    if (root) {
        const RemoveVisual visit = {root};
        Mod** data = amodsToRemove.pBuffer;
        unsigned count = amodsToRemove.size;
        Mod** begin = count == 0 ? 0 : data;
        Mod** end = count == 0 ? 0 : data + count;
        for (ModIterator it(begin); it != end; ++it) {
            if (PowerArmor_lambda_c8558838_operator_call(visit, *it) != 1) break;
        }
    }
}
struct Preview {
    BGSInventoryItem*& item;
    BGSInventoryItem::Stack*& stack;
    int operator()(BGSInventoryItem& entry) const {
        if (entry.pObject && entry.pObject->formType == 0x1d) {
            BGSInventoryItem*& found = item;
            BGSInventoryItem::Stack*& selected = stack;
            const auto checkStack = [&](BGSInventoryItem::Stack& s) -> bool {
                if (s.TestFlag(5)) {
                    found = &entry;
                    selected = &s;
                }
                return !found;
            };
            entry.ForEachStack(checkStack);
        }
        return 1;
    }
};
struct ApplyVisuals {
    NiNode*& root;
    BGSInventoryItem*& preview;
    BGSInventoryItem::Stack*& stack;
    BGSObjectInstanceExtra*& extra;
    bool& hideCore;
    int operator()(BGSInventoryItem& item) const;
};
extern int PowerArmor_lambda_fde4714d_operator_call(const ApplyVisuals*, BGSInventoryItem&);
inline int ApplyVisuals::operator()(BGSInventoryItem& item) const { return PowerArmor_lambda_fde4714d_operator_call(this, item); }
template<class F> struct ContainerVisitor { BGSInventoryItem& scratch; const F& visit; };
extern void TESContainer_ForEachContainerObject_lambda_c8ab5a56(TESContainer*, const ContainerVisitor<Preview>&);
extern void TESContainer_ForEachContainerObject_lambda_79eb443c(TESContainer*, const ContainerVisitor<ApplyVisuals>&);
inline void VisitContainer(TESContainer* container, const ContainerVisitor<Preview>& v) { TESContainer_ForEachContainerObject_lambda_c8ab5a56(container, v); }
inline void VisitContainer(TESContainer* container, const ContainerVisitor<ApplyVisuals>& v) { TESContainer_ForEachContainerObject_lambda_79eb443c(container, v); }
template<class F>
__forceinline void ForEachItem(TESObjectREFR& ref, const F& visit) {
    if (BGSInventoryList* list = ref.inventoryList) {
        ReadGuard read(list->RWLock);
        for (BGSInventoryList::Items::Iterator it(list->DataA.begin()), end(list->DataA.end()); it != end; ++it) {
            if (visit(*it) != 1) break;
        }
    } else if (TESContainer* container = TESObjectREFR_HasContainer(&ref)) {
        ContainerVisitor<F> v = {BGSInventoryItem_GetScratchItem(), visit};
        VisitContainer(container, v);
    }
}
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cf570
void SyncFurnitureVisualsToInventory(TESObjectREFR& arFurniture, bool abForce3dUpdate, BGSInventoryItem* apTempItemToAdd, bool abHideCore) {
    bool preview = apTempItemToAdd != 0;
    if (apTempItemToAdd) TESObjectREFR_AddTemporaryInventoryItem(&arFurniture, *apTempItemToAdd);
    NiNode* pfurn3d = arFurniture.Get3D() ? arFurniture.Get3D()->IsNode() : 0;
    if (pfurn3d) {
        BGSObjectInstanceExtra* old = static_cast<BGSObjectInstanceExtra*>(arFurniture.spExtraList->Get(0x35));
        if (old) {
            ScrapMods amodsToRemove;
            {
                bool stop = false;
                BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(old, VisitMods(VisitMod(stop, CollectMods(amodsToRemove))));
            }
            RemoveVisuals(pfurn3d, amodsToRemove);
        }
    }
    arFurniture.spExtraList->Remove(0x35);
    if (arFurniture.inventoryList && arFurniture.inventoryList->DataA.size) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), sizeof(BGSObjectInstanceExtra), 0, false);
        BGSObjectInstanceExtra* pfurnitureInstanceExtra = mem ? new(mem) BGSObjectInstanceExtra : 0;
        arFurniture.spExtraList->Add(pfurnitureInstanceExtra);
        BGSInventoryItem* ppreviewItem = 0;
        BGSInventoryItem::Stack* ppreviewStack = 0;
        if (preview) {
            Preview find = {ppreviewItem, ppreviewStack};
            ForEachItem(arFurniture, find);
        }
        ApplyVisuals apply = {pfurn3d, ppreviewItem, ppreviewStack, pfurnitureInstanceExtra, abHideCore};
        ForEachItem(arFurniture, apply);
    }
    if (pfurn3d && abForce3dUpdate) {
        NiUpdateData updateData;
        NiAVObject_Update(pfurn3d, updateData);
    }
}
}
}   // namespace ns_PowerArmor_SyncFurnitureVisualsToInventory

// @f4 0x1409d3700
namespace ns_PowerArmor_lambda_14c69e20_operator_call {
struct NiNode : NiAVObject {};

struct NiUpdateData {
    float time;
    void* parent;
    void* camera;
    uint32_t flags;

    NiUpdateData() : time(0.0f), parent(0), camera(0), flags(0) {}
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

struct TESForm {
    const void* vfptr;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    bool IsDeleted() const { return TestFlag(5); }
};

struct TESBoundObject : TESForm {};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
    char pad[0xC2 - sizeof(TESForm)];
    uint8_t targetType;
};
}
}

struct ExtraDataList;
struct BSExtraData {
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual void Unk_00();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra() : BSExtraData(0x35), data(0) {}
    void* data;
    char pad[8];
};
struct TBO_InstanceData;

struct LoadedRefData {
    char pad[0x168];
    char furnitureData[8];
};

struct TESObjectREFR {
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
    virtual void Unk_8B();
    virtual NiNode* Get3D() const;
    char pad[0xE0 - 8];
    LoadedRefData* loadedData;
    char pad2[0x100 - 0xE8];
    ExtraDataList* extraList;
};

struct ItemEntry {
    TESForm* item;
    uint32_t count;
};

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    ItemEntry* begin() { return empty() ? 0 : static_cast<ItemEntry*>(allocator.data); }
    ItemEntry* end() { return empty() ? 0 : static_cast<ItemEntry*>(allocator.data) + base.size; }
};

struct BGSConstructibleObject : TESForm {
    char pad[0x50 - sizeof(TESForm)];
    ItemArray* requiredItems;
    char pad2[8];
    TESForm* createdItem;
};

extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* self, unsigned char acType);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern unsigned int BGSObjectInstanceExtra_RemoveMod(BGSObjectInstanceExtra* self, BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
extern void NiAVObject_Update(NiAVObject* self, NiUpdateData& arData);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);
extern bool TESObjectREFR_IsFurniture(TESObjectREFR* self);
extern void* operator_new(unsigned __int64 aSize);
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra);
extern void BGSObjectInstanceExtra_AddMod(BGSObjectInstanceExtra* self, BGSMod::Attachment::Mod* arNewMod, unsigned char ucAttachIndex, unsigned char aucRank, bool abRemoveInvalidMods);
extern bool BGSMod_Attachment_Mod_TryAttach3DRecurse(BGSMod::Attachment::Mod* self, NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData);
extern bool PowerArmor_IsPowerArmorBattery(const TESBoundObject* apItemData);

struct FurnitureClosure {
    BGSMod::Attachment::Mod** mod;
    bool* bFlag;
};
struct RootClosure {
    NiNode** root;
};
struct ScrapMods;
struct ModsClosure {
    BGSConstructibleObject** form;
    ScrapMods* mods;
    ModsClosure(BGSConstructibleObject** f, ScrapMods* m) : form(f), mods(m) {}
};
struct FlagClosure {
    bool* found;
    const ModsClosure* inner;
    FlagClosure(bool* f, const ModsClosure& i) : found(f), inner(&i) {}
};
struct OuterClosure {
    const FlagClosure* inner;
    explicit OuterClosure(const FlagClosure& i) : inner(&i) {}
};
struct AddClosure {
    BGSMod::Attachment::Mod** mod;
    bool* bfound;
    TESBoundObject* pconstructObject;
    bool* bBattery;
    TESObjectREFR* ref;
    bool* bneedToAddMod;
    ScrapMods* mods;
    AddClosure(BGSMod::Attachment::Mod** m, bool* f, TESBoundObject* o, bool* b, TESObjectREFR* r, bool* n, ScrapMods* s)
        : mod(m), bfound(f), pconstructObject(o), bBattery(b), ref(r), bneedToAddMod(n), mods(s) {}
};
struct AddFlagClosure {
    bool* bStop;
    const AddClosure* inner;
    AddFlagClosure(bool* s, const AddClosure& i) : bStop(s), inner(&i) {}
};
struct AddOuterClosure {
    const AddFlagClosure* inner;
    explicit AddOuterClosure(const AddFlagClosure& i) : inner(&i) {}
};
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(BGSObjectInstanceExtra* self, const OuterClosure& fn);
extern int PowerArmor_lambda_c8558838_operator_call(RootClosure* self, BGSMod::Attachment::Mod* mod);
extern void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(char* self, FurnitureClosure* fn);
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(BGSObjectInstanceExtra* self, const AddOuterClosure& fn);

struct ScrapMods {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapMods() {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~ScrapMods() {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct ModIterator {
    BGSMod::Attachment::Mod** ptr;
    explicit ModIterator(BGSMod::Attachment::Mod** p) : ptr(p) {}
    BGSMod::Attachment::Mod* operator*() const { return *ptr; }
    ModIterator& operator++() { ++ptr; return *this; }
    bool operator!=(BGSMod::Attachment::Mod** end) const { return ptr != end; }
};

struct Closure {
    TESBoundObject* pconstructObject;
    TESObjectREFR* ref;
    bool* bFound;
    bool* bRemove;
    bool* bNeedCheck;
    bool* bBattery;
};

// src: PC_PDB_2019 0x1409d3700
int PowerArmor_lambda_14c69e20_operator_call(Closure* self, TESForm* apForm)
{
    if (apForm && apForm->formType == 0x8F && !apForm->IsDeleted()) {
        BGSConstructibleObject* pconstructObject = static_cast<BGSConstructibleObject*>(apForm);
        ItemArray* items = pconstructObject->requiredItems;
        if (items) {
            ItemEntry* it = items->begin();
            if (it != items->end()) {
                TESForm* first = it->item;
                if (first && first->formID == self->pconstructObject->formID) {
                    if (pconstructObject->createdItem && pconstructObject->createdItem->formType == 0x90) {
                        ExtraDataList* extraList = self->ref->extraList;
                        BGSObjectInstanceExtra* extra = static_cast<BGSObjectInstanceExtra*>(ExtraDataList_GetExtraData(extraList, 0x35));
                        *self->bFound = true;
                        if (*self->bRemove) {
                            if (extra) {
                                ScrapMods modsToRemoveA;
                                {
                                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&modsToRemoveA.allocator);
                                    BSTArrayBase_InitialReserve(&modsToRemoveA.base, functor, 1, 8);
                                }
                                {
                                    bool bfoundAttachMatch = false;
                                    BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(extra, OuterClosure(FlagClosure(&bfoundAttachMatch, ModsClosure(&pconstructObject, &modsToRemoveA))));
                                }
                                if (modsToRemoveA.base.size > 0) {
                                    BGSMod::Attachment::Mod* modToRemoveA = *static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                    BGSObjectInstanceExtra_RemoveMod(extra, modToRemoveA, 0xFF);
                                    NiNode* p3D = self->ref->Get3D();
                                    if (p3D) {
                                        NiNode* root = p3D;
                                        RootClosure rc = { &root };
                                        BGSMod::Attachment::Mod** mData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                        uint32_t mCount = modsToRemoveA.base.size;
                                        BGSMod::Attachment::Mod** mBegin = mCount == 0 ? 0 : mData;
                                        BGSMod::Attachment::Mod** mEnd = mCount == 0 ? 0 : mData + mCount;
                                        for (ModIterator m(mBegin); m != mEnd; ++m) {
                                            if (PowerArmor_lambda_c8558838_operator_call(&rc, *m) != 1)
                                                break;
                                        }
                                        NiUpdateData updateData;
                                        NiAVObject_Update(p3D, updateData);
                                    }
                                }
                            }
                        } else {
                            BGSMod::Attachment::Mod* pconstructedMod = static_cast<BGSMod::Attachment::Mod*>(pconstructObject->createdItem);
                            if (pconstructedMod->targetType == 0x1D) {
                                TESObjectREFR* ref = self->ref;
                                if (ref->loadedData && TESObjectREFR_IsFurniture(ref)) {
                                    FurnitureClosure fc = { &pconstructedMod, self->bNeedCheck };
                                    BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(self->ref->loadedData->furnitureData, &fc);
                                }
                                if (*self->bNeedCheck) {
                                    bool bneedToAddMod = true;
                                    if (extra) {
                                        bool bfoundAttachMatch = false;
                                        ScrapMods modsToRemoveA;
                                        {
                                            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&modsToRemoveA.allocator);
                                            BSTArrayBase_InitialReserve(&modsToRemoveA.base, functor, 1, 8);
                                        }
                                        {
                                            bool bStop = false;
                                            BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(extra, AddOuterClosure(AddFlagClosure(&bStop, AddClosure(&pconstructedMod, &bfoundAttachMatch, self->pconstructObject, self->bBattery, self->ref, &bneedToAddMod, &modsToRemoveA))));
                                        }
                                        if (modsToRemoveA.base.size) {
                                            NiNode* p3D = self->ref->Get3D();
                                            if (p3D) {
                                                RootClosure rc = { &p3D };
                                                BGSMod::Attachment::Mod** mData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                                uint32_t mCount = modsToRemoveA.base.size;
                                                BGSMod::Attachment::Mod** mBegin = mCount == 0 ? 0 : mData;
                                                BGSMod::Attachment::Mod** mEnd = mCount == 0 ? 0 : mData + mCount;
                                                for (ModIterator m(mBegin); m != mEnd; ++m) {
                                                    if (PowerArmor_lambda_c8558838_operator_call(&rc, *m) != 1)
                                                        break;
                                                }
                                            }
                                            BGSMod::Attachment::Mod** rData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                            uint32_t rCount = modsToRemoveA.base.size;
                                            BGSMod::Attachment::Mod** rBegin = rCount == 0 ? 0 : rData;
                                            BGSMod::Attachment::Mod** rEnd = rCount == 0 ? 0 : rData + rCount;
                                            for (ModIterator m(rBegin); m != rEnd; ++m)
                                                BGSObjectInstanceExtra_RemoveMod(extra, *m, 0xFF);
                                        }
                                    } else {
                                        void* mem = operator_new(0x28);
                                        extra = mem ? new (mem) BGSObjectInstanceExtra() : 0;
                                        ExtraDataList_AddExtra(self->ref->extraList, extra);
                                    }
                                    if (bneedToAddMod) {
                                        BGSObjectInstanceExtra_AddMod(extra, pconstructedMod, 0, 1, true);
                                        NiNode* p3D = self->ref->Get3D();
                                        if (p3D) {
                                            BGSMod_Attachment_Mod_TryAttach3DRecurse(pconstructedMod, p3D, 0, 0);
                                            if (PowerArmor_IsPowerArmorBattery(self->pconstructObject))
                                                *self->bBattery = true;
                                            NiUpdateData updateData;
                                            NiAVObject_Update(p3D, updateData);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return !*self->bFound;
}
}   // namespace ns_PowerArmor_lambda_14c69e20_operator_call
