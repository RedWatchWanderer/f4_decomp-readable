// The nested types of TESObjectREFR
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "enums/BSContainer.h"
#include "enums/ITEM_REMOVE_REASON.h"
#include "shared/BSTTuple.h"
#include "types/BGSInventoryItem.h"

class TESObjectREFR::AddOutfitFunctor
{
public:
    AddOutfitFunctor(TESObjectREFR *, unsigned short, BGSOutfit *);
    void SetOutfit(BGSOutfit *);
    BSContainer::ForEachResult operator()(TESForm *);
    TESObjectREFR *pRef;   // 0x0
    BGSOutfit *pOutfit;   // 0x8
    unsigned short usLevel;   // 0x10
};   // 0x18

struct TESObjectREFR::CullOrShowReferencesFunctor
{
public:
    CullOrShowReferencesFunctor(bool);
    BSContainer::ForEachResult operator()(TESObjectREFR *);
    bool bShow;   // 0x0
};   // 0x1

class TESObjectREFR::FindLeveledItemObjectFunctor
{
public:
    FindLeveledItemObjectFunctor(unsigned int);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    bool QFound() const;
    TESBoundObject *QFoundObj() const;
    unsigned int QFoundStackID() const;
    unsigned int QCount() const;
    unsigned int iLevItemFormID;   // 0x0
    TESBoundObject *pFoundObj;   // 0x8
    const BGSInventoryItem *pCurrentItem;   // 0x10
    unsigned int uiStackID;   // 0x18
    unsigned int uiCount;   // 0x1c
};   // 0x20

class TESObjectREFR::FindRefFunctor
{
public:
    FindRefFunctor(const TESObjectREFR::FindRefFunctor &);
    FindRefFunctor(TESObjectREFR &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    bool QFound() const;
    unsigned int QFoundStackID() const;
    TESObjectREFR::FindRefFunctor &operator=(const TESObjectREFR::FindRefFunctor &);
    TESObjectREFR &rRef;   // 0x0
    bool bFound;   // 0x8
    unsigned int uiStackID;   // 0xc
};   // 0x10

class TESObjectREFR::HandleOutfitItemsFunctor
{
public:
    union SecondData
    {
        ExtraDataList *pExtra;
        unsigned int uiStackID;
    };
    // virtual functions of this class in vftable order
    // (of two overloads the compiler places the last declared first)
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    virtual BSContainer::ForEachResult operator()(const BSTTuple<TESBoundObject *,TESObjectREFR::HandleOutfitItemsFunctor::SecondData> &) = 0;
    HandleOutfitItemsFunctor(const TESObjectREFR::HandleOutfitItemsFunctor &);
    HandleOutfitItemsFunctor(unsigned int, TESObjectREFR &);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    void HandleCollectedItems();
    TESObjectREFR::HandleOutfitItemsFunctor &operator=(const TESObjectREFR::HandleOutfitItemsFunctor &);
    BSTArray<BSTTuple<TESBoundObject *,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>,BSTArrayHeapAllocator> OutfitObjectCollectionA;   // 0x8
    unsigned int uiStackIndex;   // 0x20
    unsigned int uiOutfitID;   // 0x24
    TESBoundObject *pCurrentObject;   // 0x28
    TESObjectREFR &rInventoryOwner;   // 0x30
    static void SetSecondDataAsExtraData(ExtraDataList &, unsigned int, TESObjectREFR::HandleOutfitItemsFunctor::SecondData &);
    static void SetSecondDataAsStackIndex(ExtraDataList &, unsigned int, TESObjectREFR::HandleOutfitItemsFunctor::SecondData &);
    void (*SetSecondDataFn)(ExtraDataList &, unsigned int, TESObjectREFR::HandleOutfitItemsFunctor::SecondData &);   // 0x38
};   // 0x40

class TESObjectREFR::IsObjectStackEquippedFunctor
{
public:
    IsObjectStackEquippedFunctor(TESBoundObject *, unsigned int);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    bool QEquipped() const;
    TESBoundObject *pObject;   // 0x0
    unsigned int uiStackID;   // 0x8
    bool bEquipped;   // 0xc
};   // 0x10

struct TESObjectREFR::RemoveItemData
{
public:
    RemoveItemData(TESBoundObject *, int, ITEM_REMOVE_REASON, unsigned int, TESObjectREFR *, const NiPoint3 *, const NiPoint3 *);
    __declspec(align(8)) uint8_t StackDataA[0x20];   // BSTSmallArray<unsigned int,4>, 0x0
    TESBoundObject *pObject;   // 0x20
    int iNumber;   // 0x28
    ITEM_REMOVE_REASON eReason;   // 0x2c
    TESObjectREFR *pOtherContainer;   // 0x30
    const NiPoint3 *pDropLoc;   // 0x38
    const NiPoint3 *pRotate;   // 0x40
};   // 0x48

struct TESObjectREFR::TESAudioAcousticSpaceAutoLocker
{
public:
    TESAudioAcousticSpaceAutoLocker();
    ~TESAudioAcousticSpaceAutoLocker();
};   // 0x1
