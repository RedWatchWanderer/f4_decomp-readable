// BSTSet.h: the engine's hash set (in the original: bscore/bstset.h), one definition for all its item types. Its table is
// a BSTScatterTable whose entries hold the item once and answer it as the key and as the value.
//
// A member function of the game is one line, for example
//   template bool BSTSet<TESForm*>::SetBase::GetIsElement(TESForm* const&) const;
// Names and parameters are those of the original type records (1.10.155). SetBase, TableBase, TableKernel and TableEntry are
// this project's short names for the base classes with their full argument lists, and so is the default of BSTSet's last argument.
#pragma once
#include "BSTScatterTable.h"

template<class K, class V> struct BSTSetKeyValuePolicy
{
    typedef const K& KeyResult;

    BSTSetKeyValuePolicy(const BSTSetKeyValuePolicy& arCopy) : Item(arCopy.Item) {}
    BSTSetKeyValuePolicy(const K& aKey, const V&) : Item(aKey) {}
    ~BSTSetKeyValuePolicy() {}
    const K& QKey() const { return Item; }
    const V& QValue() const { return Item; }
    void SetValue(const V& aValue) { Item = aValue; }
    void Set(const BSTSetKeyValuePolicy& aSource) { Set(aSource.Item, aSource.Item); }
    void Set(const K& aKey, const V&) { Item = aKey; }

    K Item;
};

template<class K, template<class> class HashPolicy, template<class> class Allocator> struct BSTSetTraits
{
    typedef K KeyType;
    typedef BSTScatterTable<K, K, BSTSetKeyValuePolicy, HashPolicy, Allocator, 8> TableType;
};

template<class Traits> class BSTSetBase : public Traits, protected Traits::TableType
{
public:
    typedef BSTSetBase<Traits> SetBase;
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::TableType TableType;
    typedef typename TableType::TableBase TableBase;
    typedef typename TableType::TableKernel TableKernel;
    typedef typename TableType::TableEntry TableEntry;

    // These make a functor for items into one for the keys and values of the table.
    template<class Functor> struct SetForEachShimFunctor
    {
        SetForEachShimFunctor(Functor& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const KeyType& aItem, const KeyType&) { return rFunctor(aItem); }

        Functor& rFunctor;
    };
    template<class Functor> struct SetForEachConstShimFunctor
    {
        SetForEachConstShimFunctor(const Functor& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const KeyType& aItem, const KeyType&) const { return rFunctor(aItem); }

        const Functor& rFunctor;
    };
    // Adds every item it is called with to another set.
    template<class TargetTraits> struct CopyValues
    {
        CopyValues(BSTSetBase<TargetTraits>& arTarget) : rTarget(arTarget) {}
        BSContainer::ForEachResult operator()(const KeyType& aItem) const
        {
            rTarget.AddElement(aItem);
            return BSContainer::Continue;
        }

        BSTSetBase<TargetTraits>& rTarget;
    };

    BSTSetBase() {}
    BSTSetBase(unsigned int auiBaseSize) : TableType(auiBaseSize) {}
    ~BSTSetBase() {}

    bool GetIsElement(const KeyType& arElem) const
    {
        KeyType result;
        return this->GetAtImpl(arElem, result);
    }
    bool AddElement(const KeyType& aItem) { return this->SetAtImpl(aItem, aItem); }
    bool AddElementUnique(const KeyType& aItem) { return this->SetAtIfNotPresentImpl(aItem, aItem); }
    bool RemoveElement(const KeyType& aItem) { return this->RemoveImpl(aItem); }
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
    unsigned int QSize() const { return this->QSizeImpl(); }
    template<class Functor> void ForEach(Functor& arFunctor) const
    {
        SetForEachShimFunctor<Functor> functor(arFunctor);
        this->ForEachImpl(functor);
    }
    template<class Functor> void ForEach(const Functor& arFunctor) const
    {
        this->ForEachImpl(SetForEachConstShimFunctor<Functor>(arFunctor));
    }
    template<class TargetTraits> void CopyTo(BSTSetBase<TargetTraits>& arRhs) const
    {
        if (this != &arRhs)
        {
            arRhs.Clear(false);
            ForEach(CopyValues<TargetTraits>(arRhs));
        }
    }
};

template<class K, template<class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<K, HashPolicy, BSTScatterTableHeapAllocator> >
{
public:
    BSTSet() {}
    BSTSet(unsigned int auiBaseSize) : BSTSet::SetBase(auiBaseSize) {}
};
