// BGSInventoryItem: class, one kind of object in an inventory with its stacks
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Functions without a body are only declared.
#pragma once
#include "f4_common.h"
#include "enums/BSContainer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmartPointer.h"
#include "enums/BIPED_OBJECT.h"
#include "enums/EXTRA_DATA_TYPE.h"

template<class T0, class T1> class BSPointerHandle;
template<class T0> class BSScrapArray;
template<int V0, int V1> class BSUntypedPointerHandle;
class AlchemyItem;
class BGSEquipSlot;
class BGSInventoryEquipSlotIndex;
class BGSInventoryEquipSlots;
class BGSKeyword;
class BGSKeywordForm;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSCriticalSection;
class EnchantmentItem;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
namespace BGSMod { namespace Attachment { class Mod; }}

class BGSInventoryItem
{
public:
    class CheckExtraDataFunctor;
    class CheckStackIDFunctor;
    class ClearEquipFlagsFunctor;
    class CompareExtraDataFunctor;
    class FindEquippedStackFunctor;
    class GetEquippedStackFunctor;
    class HasExtraDataFunctor;
    class IsUIEquivalentStackFunctor;
    class ModCountFunctor;
    class ModifyModDataFunctor;
    class SetFlagFunctor;
    class SetHealthFunctor;
    class Stack;
    class StackDataCompareFunctor;
    class StackDataWriteFunctor;
    class WriteTextExtra;
    class GetEquippedStackFunctor
    {
    public:
        GetEquippedStackFunctor(TESBoundObject *, const BGSEquipSlot *);
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
        const BGSInventoryItem::Stack *QFoundStack() const;
        unsigned int QStackID() const;
        const BGSInventoryItem::Stack *pFoundStack;   // 0x0
        unsigned short usFoundStackID;   // 0x8
        TESBoundObject *pObject;   // 0x10
        const BGSEquipSlot *pEquipSlot;   // 0x18
    };   // 0x20
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7,
        };
        // virtual functions of this class in vftable order
        virtual ~Stack();
        Stack(const BGSInventoryItem::Stack &);
        Stack(const ExtraDataList *, unsigned int, unsigned short);
        void MakeDeepCopy(BSTSmartPointer<BGSInventoryItem::Stack,BSTSmartPointerIntrusiveRefCount> &) const;
        bool operator==(const BGSInventoryItem::Stack &) const;
        bool IsUIEqual(const BGSInventoryItem::Stack &) const;
        const ExtraDataList &QExtra() const;
        ExtraDataList &QExtra();
        void SetExtra(ExtraDataList *);
        unsigned int QCount() const { return uiCount; }
        void SetCount(unsigned int auiCount) { uiCount = auiCount; }
        const BGSInventoryItem::Stack *QNext() const { return spNextStack.GetPtr(); }
        static unsigned short QExcludedFlags();
        void SetFlag(BGSInventoryItem::Stack::Flag, bool);
        void SetFlags(unsigned short, bool);
        bool IsFlagSet(BGSInventoryItem::Stack::Flag) const;
        unsigned short GetFlags(unsigned short) const;
        bool IsEquipped(BGSInventoryEquipSlotIndex) const;
        bool IsEquipped() const;
        BGSInventoryEquipSlots GetEquipSlots() const;
        bool IsEquipStateLocked() const;
        bool HasKeyword(const BGSKeyword *, const BGSKeywordForm *) const;
        void SaveGame(BGSSaveFormBuffer *) const;
        void LoadGame(BGSLoadFormBuffer *);
        void InitLoadGame(BGSLoadFormBuffer *);
        BGSInventoryItem::Stack &operator=(const BGSInventoryItem::Stack &);
    protected:
        void InsertStack(BGSInventoryItem::Stack *);
    public:
        static const unsigned int ALL_STACKS;
        BSTSmartPointer<BGSInventoryItem::Stack,BSTSmartPointerIntrusiveRefCount> spNextStack;   // 0x10
        BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount> spExtra;   // 0x18
        unsigned int uiCount;   // 0x20
        unsigned short usFlags;   // 0x24
    };   // 0x28
    class StackDataCompareFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual bool CompareData(const BGSInventoryItem::Stack &) = 0;
        virtual bool UseDefaultStackIfNoMatch() const;
    };   // 0x8
    class StackDataWriteFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &) = 0;
        StackDataWriteFunctor();
        void WriteData(TESBoundObject &, BGSInventoryItem::Stack &);
        bool QShouldSplitStacks() const;
        bool QTransferEquippedToSplitStack() const;
        bool bShouldSplitStacks;   // 0x8
        bool bTransferEquippedToSplitStack;   // 0x9
    };   // 0x10
    class WriteTextExtra : public BGSInventoryItem::StackDataWriteFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
        WriteTextExtra(const BGSInventoryItem::WriteTextExtra &);
        WriteTextExtra(const char *);
        bool QShouldSplitStacks() const;
        BGSInventoryItem::WriteTextExtra &operator=(const BGSInventoryItem::WriteTextExtra &);
        const char *pName;   // 0x10
    };   // 0x18
    class CheckExtraDataFunctor : public BGSInventoryItem::StackDataCompareFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual bool CompareData(const BGSInventoryItem::Stack &);
        CheckExtraDataFunctor(const ExtraDataList *);
        const ExtraDataList *pExtra;   // 0x8
    };   // 0x10
    class CheckStackIDFunctor : public BGSInventoryItem::StackDataCompareFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual bool CompareData(const BGSInventoryItem::Stack &);
        CheckStackIDFunctor(unsigned int);
        unsigned int uiTargetIndex;   // 0x8
    };   // 0x10
    class ClearEquipFlagsFunctor : public BGSInventoryItem::StackDataWriteFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    };   // 0x10
    class CompareExtraDataFunctor : public BGSInventoryItem::StackDataCompareFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual bool CompareData(const BGSInventoryItem::Stack &);
        CompareExtraDataFunctor(const ExtraDataList *);
        const ExtraDataList *pExtra;   // 0x8
    };   // 0x10
    class FindEquippedStackFunctor : public BGSInventoryItem::StackDataCompareFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual bool CompareData(const BGSInventoryItem::Stack &);
    };   // 0x8
    class HasExtraDataFunctor : public BGSInventoryItem::StackDataCompareFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual bool CompareData(const BGSInventoryItem::Stack &);
        HasExtraDataFunctor(unsigned char);
        unsigned char cExtraType;   // 0x8
    };   // 0x10
    class IsUIEquivalentStackFunctor : public BGSInventoryItem::StackDataCompareFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual bool CompareData(const BGSInventoryItem::Stack &);
        IsUIEquivalentStackFunctor(BGSInventoryItem::Stack *);
        BSTSmartPointer<BGSInventoryItem::Stack,BSTSmartPointerIntrusiveRefCount> spModelStack;   // 0x8
    };   // 0x10
    class ModCountFunctor : public BGSInventoryItem::StackDataWriteFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
        ModCountFunctor(int);
        int QDelta() const;
        int iDelta;   // 0x10
    };   // 0x18
    class ModifyModDataFunctor : public BGSInventoryItem::StackDataWriteFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
        ModifyModDataFunctor(const BGSInventoryItem::ModifyModDataFunctor &);
        ModifyModDataFunctor(BGSMod::Attachment::Mod *, const unsigned char, const bool, bool *);
        bool QEquipLocked() const;
        TESBoundObject *QFoundObject() const;
        BGSInventoryItem::ModifyModDataFunctor &operator=(const BGSInventoryItem::ModifyModDataFunctor &);
        BGSMod::Attachment::Mod *pMod;   // 0x10
        TESBoundObject *pFoundObj;   // 0x18
        bool *pSuccess;   // 0x20
        const unsigned char ucSlotIndex;   // 0x28
        const bool bAttach;   // 0x29
        bool bEquipLocked;   // 0x2a
    };   // 0x30
    class SetFlagFunctor : public BGSInventoryItem::StackDataWriteFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
        SetFlagFunctor(BGSInventoryItem::Stack::Flag, bool);
        BGSInventoryItem::Stack::Flag eFlag;   // 0x10
        bool bSetting;   // 0x14
    };   // 0x18
    class SetHealthFunctor : public BGSInventoryItem::StackDataWriteFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
        SetHealthFunctor(float);
        float fHealth;   // 0x10
    };   // 0x18
    BGSInventoryItem(BGSInventoryItem &&);
    BGSInventoryItem(const BGSInventoryItem &);
    BGSInventoryItem(TESBoundObject *, const BGSInventoryItem::Stack &);
    BGSInventoryItem(TESBoundObject *, ExtraDataList *, unsigned int);
    BGSInventoryItem();
    ~BGSInventoryItem();
    static BGSInventoryItem &GetScratchItem();
    void SetBaseObject(TESBoundObject *, unsigned int);
    void SetData(TESBoundObject *, ExtraDataList *, unsigned int);
    const BGSInventoryItem &operator=(BGSInventoryItem &&);
    const BGSInventoryItem &operator=(const BGSInventoryItem &);
    void ShareWith(BGSInventoryItem &) const;
    TESBoundObject *QObject() const { return pObject; }   // 0x14012b0b0
    unsigned int SumStackCounts() const;
    TBO_InstanceData *GetInstanceData(unsigned int) const;
    unsigned int GetInstanceDataStack(const TBO_InstanceData *) const;
    float GetTotalWeight() const;
    int GetTotalValue() const;
    bool IsQuestObject(unsigned int) const;
    bool CanBePickedUp() const;
    const char *GetDisplayFullName(const ExtraDataList &) const;
    const char *GetDisplayFullName(unsigned int) const;
    static const char *GetDisplayFullName(TESBoundObject &, const ExtraDataList &);
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(BGSLoadFormBuffer *);
    bool IsEquipped(unsigned int) const;
    bool IsEquipped(BIPED_OBJECT) const;
    unsigned int GetEquippedCount() const;
    unsigned int GetEquippedSlots(BSScrapArray<BGSEquipSlot const *> &) const;
    unsigned int GetEquippedStackID() const;
    bool HasExtra(unsigned int, EXTRA_DATA_TYPE) const;
    bool HasExtra(EXTRA_DATA_TYPE) const;
    const ExtraDataList *GetExtraDataAt(unsigned int) const;
    void SetEquipStateLocked(bool);
    void SetEquipState(bool, const ExtraDataList *, const BGSEquipSlot *, unsigned int, bool, bool);
    void SetEquipState(bool, unsigned int, const BGSEquipSlot *, unsigned int, bool, bool);
    char GetQuickkeyIndex(unsigned int) const;
    void SetQuickkeyIndex(unsigned int, char);
    void ToggleFavorite(unsigned int);
    int GetInventoryValue(unsigned short, bool) const;
    int GetInventoryValue(unsigned int, bool) const;
    int GetInventoryValue(bool) const;
    TESForm *GetOwnerForm() const;
    unsigned int GetStealValue(TESForm *, unsigned int, int, bool) const;
    void Poison(AlchemyItem *, unsigned int);
    void Enchant(EnchantmentItem *);
    bool IsEmpty() const;
    bool RemoveStack(BGSInventoryItem::Stack *);
    unsigned int RemoveFromStack(unsigned int, unsigned int, bool, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >);
    bool HasMultipleStacks() const;
    bool IsTopStack(const BGSInventoryItem::Stack *) const;
    const BGSInventoryItem::Stack &QTopStack() const;
    bool IsAnyStackFlagged(BGSInventoryItem::Stack::Flag) const;
    unsigned int GetStackCount() const;
    const BGSInventoryItem::Stack *GetStackAt(unsigned int) const;
    void MergeStacks();
    bool FindAndWriteStackData(BGSInventoryItem::StackDataCompareFunctor &, BGSInventoryItem::StackDataWriteFunctor &, bool, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >);
    void MassWriteStackData(BGSInventoryItem::StackDataCompareFunctor &, BGSInventoryItem::StackDataWriteFunctor &, bool, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >);
protected:
    void WriteStackData(BSTSmartPointer<BGSInventoryItem::Stack,BSTSmartPointerIntrusiveRefCount>, BGSInventoryItem::StackDataWriteFunctor &);
public:
    // both call the functor on one stack after the other until it says to stop
    template <class F> BSContainer::ForEachResult ForEachStack(F &) const;
    template <class F> BSContainer::ForEachResult ForEachStack(const F &) const;
    template <class F> BSContainer::ForEachResult ForEachExtraList(F &) const;
    template <class F> BSContainer::ForEachResult ForEachExtraList(const F &) const;
public:
    static BSCriticalSection InventoryCS;
    TESBoundObject *pObject;   // 0x0
    BSTSmartPointer<BGSInventoryItem::Stack,BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};   // 0x10
